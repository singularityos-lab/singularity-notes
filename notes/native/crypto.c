#include <foundation/runtime.h>
#include <gnutls/crypto.h>
#include <gnutls/gnutls.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum { key_length = 32, nonce_length = 12, tag_length = 16 };

typedef struct {
    size_t length;
    uint8_t data[];
} Buffer;

static Buffer *buffer_new(size_t length)
{
    Buffer *made = malloc(sizeof *made + length + 1);
    if (made) made->length = length;
    return made;
}

const uint8_t *notes_crypto_data(uint64_t buffer) { return ((Buffer *) (uintptr_t) buffer)->data; }

uint64_t notes_crypto_size(uint64_t buffer) { return ((Buffer *) (uintptr_t) buffer)->length; }

void notes_crypto_free(uint64_t buffer)
{
    Buffer *held = (Buffer *) (uintptr_t) buffer;
    if (!held) return;
    gnutls_memset(held->data, 0, held->length);
    free(held);
}

uint64_t notes_crypto_random(uint64_t length)
{
    Buffer *made = buffer_new(length);
    if (!made) return 0;
    if (gnutls_rnd(GNUTLS_RND_KEY, made->data, length) == 0) return (uintptr_t) made;
    free(made);
    return 0;
}

uint64_t notes_crypto_derive(const fdn_string *password, const uint8_t *salt, uint64_t salt_length, uint32_t iterations)
{
    gnutls_datum_t pass = { (unsigned char *) password->data, (unsigned int) password->length };
    gnutls_datum_t grain = { (unsigned char *) salt, (unsigned int) salt_length };
    Buffer *made = buffer_new(key_length);
    if (!made) return 0;
    if (gnutls_pbkdf2(GNUTLS_MAC_SHA256, &pass, &grain, iterations, made->data, key_length) == 0) return (uintptr_t) made;
    free(made);
    return 0;
}

static uint64_t run(const uint8_t *key, const uint8_t *nonce, const uint8_t *data, uint64_t length, int sealing)
{
    gnutls_aead_cipher_hd_t cipher;
    gnutls_datum_t secret = { (unsigned char *) key, key_length };
    if (!sealing && length < tag_length) return 0;
    if (gnutls_aead_cipher_init(&cipher, GNUTLS_CIPHER_AES_256_GCM, &secret) != 0) return 0;
    Buffer *made = buffer_new(length + tag_length);
    int failure = -1;
    if (made) {
        failure = sealing
            ? gnutls_aead_cipher_encrypt(cipher, nonce, nonce_length, NULL, 0, tag_length, data, length, made->data, &made->length)
            : gnutls_aead_cipher_decrypt(cipher, nonce, nonce_length, NULL, 0, tag_length, data, length, made->data, &made->length);
    }
    gnutls_aead_cipher_deinit(cipher);
    if (failure == 0) return (uintptr_t) made;
    free(made);
    return 0;
}

uint64_t notes_crypto_seal(const uint8_t *key, const uint8_t *nonce, const uint8_t *plain, uint64_t length)
{
    return run(key, nonce, plain, length, 1);
}

uint64_t notes_crypto_open(const uint8_t *key, const uint8_t *nonce, const uint8_t *sealed, uint64_t length)
{
    return run(key, nonce, sealed, length, 0);
}
