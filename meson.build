project('singularity-notes', 'c',
  version: '0.1.0',
  meson_version: '>= 0.59.0'
)

i18n = import('i18n')
add_project_arguments('-DGETTEXT_PACKAGE="singularity-notes"', language: 'c')
subdir('po')

if get_option('legacy_vala')
  add_languages('vala', native: false)

  gtk_dep  = dependency('sit-1')
  gee_dep  = dependency('gee-0.8')
  gio_dep  = dependency('gio-2.0')
  json_dep = dependency('json-glib-1.0')
  soup_dep = dependency('libsoup-3.0')
  gst_dep  = dependency('gstreamer-1.0')
  poppler_dep = dependency('poppler-glib')
  xml_dep  = dependency('libxml-2.0')
  zlib_dep = dependency('zlib')
  gnutls_dep = dependency('gnutls', version: '>= 3.6.13')
  pangocairo_dep = dependency('pangocairo')
  m_dep = meson.get_compiler('c').find_library('m', required: false)

  libsingularity_dep = dependency('singularity-1.0',
    fallback: ['libsingularity', 'libsingularity_dep']
  )

  if not meson.is_subproject() and libsingularity_dep.type_name() == 'internal'
    libsingularity_vapi_dir = join_paths(meson.project_build_root(), 'subprojects', 'libsingularity')
    add_project_arguments(['--vapidir=' + libsingularity_vapi_dir], language: 'vala')
  endif

  add_project_arguments(['--vapidir', meson.current_source_dir() / 'legacy' / 'src' / 'crypto', '--pkg', 'notes-crypto', '--pkg', 'zlib'], language: 'vala')
  crypto_inc = include_directories('legacy/src/crypto')

  gnome = import('gnome')
  resources = gnome.compile_resources(
    'singularity-notes-resources',
    'resources/dev.sinty.notes.gresource.xml',
    source_dir: meson.current_source_dir() / 'data' / 'icons',
  )

  model_sources = files(
    'legacy/src/rich_text.vala',
    'legacy/src/page_doc.vala',
    'legacy/src/notebook.vala',
    'legacy/src/sync_merge.vala',
    'legacy/src/sync_remote.vala',
    'legacy/src/sync_engine.vala',
  )

  core_sources = files(
    'legacy/src/tags.vala',
    'legacy/src/history.vala',
    'legacy/src/templates.vala',
    'legacy/src/lock.vala',
    'legacy/src/attachments.vala',
    'legacy/src/ocr_index.vala',
    'legacy/src/ink/ink.vala',
    'legacy/src/media/recording.vala',
    'legacy/src/math/math.vala',
    'legacy/src/math/equation_files.vala',
    'legacy/src/io/zip.vala',
    'legacy/src/io/render.vala',
    'legacy/src/io/export.vala',
    'legacy/src/io/html_md.vala',
    'legacy/src/io/clipboard.vala',
    'legacy/src/io/import.vala',
    'legacy/src/io/onenote.vala',
    'legacy/src/ink/handwriting.vala',
    'legacy/src/ink/hw_net.vala',
    'legacy/src/collab/collab.vala',
    'legacy/src/collab/web_access.vala',
    'legacy/src/crypto/notes_crypto.c',
  )

  ui_sources = files(
    'legacy/src/editor/objects.vala',
    'legacy/src/ink/ink_surface.vala',
    'legacy/src/math/math_assistant.vala',
    'legacy/src/editor/table_object.vala',
    'legacy/src/editor/rich_editor.vala',
    'legacy/src/ink/ink_object.vala',
    'legacy/src/media/media.vala',
    'legacy/src/canvas.vala',
    'legacy/src/page_view.vala',
    'legacy/src/ribbon.vala',
    'legacy/src/dialogs.vala',
    'legacy/src/services.vala',
    'legacy/src/notes_bus.vala',
    'legacy/src/agent_intents.vala',
    'legacy/src/collab.vala',
  )

  notes_deps = [gtk_dep, gee_dep, gio_dep, json_dep, soup_dep, gst_dep, poppler_dep, xml_dep, zlib_dep, gnutls_dep, pangocairo_dep, m_dep, libsingularity_dep]

  executable('singularity-notes',
    model_sources + core_sources + ui_sources + files(
      'legacy/src/sync_controller.vala',
      'legacy/src/window.vala',
      'legacy/src/note_row.vala',
      'legacy/src/search.vala',
      'legacy/src/app.vala',
    ) + [resources],
    dependencies: notes_deps,
    include_directories: crypto_inc,
    install: true
  )

  notes_test = executable('notes-test',
    model_sources + core_sources + files('legacy/tests/notes_test.vala'),
    dependencies: notes_deps,
    include_directories: crypto_inc,
  )
  test('notes', notes_test, env: ['TMPDIR=' + meson.current_build_dir(), 'GSETTINGS_BACKEND=memory'])

  sync_test = executable('notes-sync-test',
    model_sources + core_sources + files('legacy/tests/sync_test.vala'),
    dependencies: notes_deps,
    include_directories: crypto_inc,
  )
  test('notes-sync', sync_test, env: ['TMPDIR=' + meson.current_build_dir()])

  foreach t : ['onenote', 'handwriting', 'collab', 'clipboard']
    t_exe = executable('notes-' + t + '-test',
      model_sources + core_sources + files('legacy/tests/' + t + '_test.vala'),
      dependencies: notes_deps,
      include_directories: crypto_inc,
    )
    test('notes-' + t, t_exe, env: ['TMPDIR=' + meson.current_build_dir(), 'XDG_RUNTIME_DIR=' + meson.current_build_dir(), 'GSETTINGS_BACKEND=memory', 'NOTES_FIXTURES=' + meson.current_source_dir() / 'notes' / 'tests' / 'fixtures', 'NOTES_HANDWRITING_DATA=' + meson.current_source_dir() / 'data' / 'handwriting' / 'letters.json', 'NOTES_HANDWRITING_MODEL=' + meson.current_source_dir() / 'data' / 'handwriting' / 'words.shwn'], timeout: 300)
  endforeach

  executable('notes-sync-e2e',
    model_sources + core_sources + files('legacy/tests/sync_e2e.vala'),
    dependencies: notes_deps,
    include_directories: crypto_inc,
  )

  format_test = executable('notes-format-test',
    model_sources + core_sources + files('legacy/tests/format_test.vala'),
    dependencies: notes_deps,
    include_directories: crypto_inc,
  )
  test('notes-format', format_test, env: ['TMPDIR=' + meson.current_build_dir(), 'XDG_RUNTIME_DIR=' + meson.current_build_dir(), 'NOTES_FIXTURES=' + meson.current_source_dir() / 'notes' / 'tests' / 'fixtures'])

  shared_module('singularity-notes-card',
    files('legacy/card/agent_card.vala', 'legacy/src/note_row.vala', 'legacy/src/page_doc.vala', 'legacy/src/rich_text.vala', 'legacy/src/sync_merge.vala'),
    dependencies: [gtk_dep, gee_dep, json_dep, m_dep, libsingularity_dep],
    install: true,
    install_dir: get_option('libdir') / 'singularity' / 'cards'
  )
  shared_module('singularity-notes-widget',
    files('legacy/widget/pinned_widget.vala'),
    dependencies: [gtk_dep, gee_dep, libsingularity_dep],
    install: true,
    install_dir: get_option('libdir') / 'singularity' / 'widgets'
  )
else
  foundation_binary = get_option('foundation_binary')
  if foundation_binary == ''
    run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'singularity-notes', check: true)
    custom_target('singularity-notes',
      output: 'singularity-notes',
      command: [find_program('foundationc'), 'build', meson.current_source_dir() / 'singularity-notes',
                '--backend', 'llvm', '-o', '@OUTPUT@'],
      build_always_stale: true,
      build_by_default: true,
      install: true,
      install_dir: get_option('bindir')
    )
  else
    install_data(foundation_binary,
      rename: 'singularity-notes',
      install_mode: 'rwxr-xr-x',
      install_dir: get_option('bindir')
    )
  endif

  modules = [
    ['singularity-notes-card', 'card', 'cards', 'singularity_notes_card', get_option('foundation_card')],
    ['singularity-notes-widget', 'widget', 'widgets', 'singularity_notes_widget', get_option('foundation_widget')],
  ]
  foreach module : modules
    if module[4] == ''
      run_command('foundation', 'package', 'prepare', meson.current_source_dir(), check: true)
      bundle = custom_target(module[0] + '-bundle',
        output: module[0] + '-bundle',
        command: [find_program('foundationc'), 'build-library', meson.current_source_dir() / module[1],
                  '--backend', 'llvm', '--kind', 'shared', '-o', '@OUTPUT@'],
        build_always_stale: true
      )
      custom_target(module[0] + '-module',
        input: bundle,
        output: 'lib' + module[0] + '.so',
        command: ['cp', '@INPUT@' / 'lib' / 'lib' + module[3] + '.so', '@OUTPUT@'],
        build_by_default: true,
        install: true,
        install_dir: get_option('libdir') / 'singularity' / module[2]
      )
    else
      install_data(module[4],
        rename: 'lib' + module[0] + '.so',
        install_mode: 'rwxr-xr-x',
        install_dir: get_option('libdir') / 'singularity' / module[2]
      )
    endif
  endforeach

  install_subdir('data/icons/scalable',
    install_dir: get_option('datadir') / 'singularity-notes' / 'icons' / 'hicolor' / 'scalable',
    strip_directory: true
  )
endif

install_data('card/dev.sinty.notes.card',
  install_dir: get_option('datadir') / 'singularity' / 'cards'
)

install_data('widget/dev.sinty.notes.pinned.widget',
  install_dir: get_option('datadir') / 'singularity' / 'widgets'
)

install_data('data/capabilities/dev.sinty.Collab.Note1.ini',
  install_dir: get_option('datadir') / 'singularity' / 'capabilities')
install_data('data/capabilities/dev.sinty.Notes1.ini',
  install_dir: get_option('datadir') / 'singularity' / 'capabilities'
)

install_data('data/share-targets/dev.sinty.notes.clip.ini',
  install_dir: get_option('datadir') / 'singularity' / 'share-targets'
)

install_data('data/search-providers/dev.sinty.notes.ini',
  install_dir: get_option('datadir') / 'singularity' / 'search-providers'
)

service_conf = configuration_data()
service_conf.set('bindir', get_option('prefix') / get_option('bindir'))
configure_file(
  input: 'data/dev.sinty.notes.service.in',
  output: 'dev.sinty.notes.service',
  configuration: service_conf,
  install: true,
  install_dir: get_option('datadir') / 'dbus-1' / 'services'
)

install_data('data/dev.sinty.notes.desktop',
  install_dir: get_option('datadir') / 'applications'
)

install_data('data/dev.sinty.notes.gschema.xml',
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas'
)

install_data('data/handwriting/letters.json', 'data/handwriting/words.shwn',
  install_dir: get_option('datadir') / 'singularity-notes' / 'handwriting'
)

install_data('data/dev.sinty.notes.json',
  install_dir: get_option('datadir') / 'singularity' / 'app-settings'
)

install_data('data/icons/dev.sinty.notes.svg',
  install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
)

iride = find_program('iride', required: get_option('iride'))
if iride.found()
  custom_target('iride-icon',
    input: 'data/icons/iride/iride.json',
    output: 'dev.sinty.notes.iride',
    depend_files: files(
      'data/icons/iride/layers/000.svg',
      'data/icons/iride/layers/001.svg',
      'data/icons/iride/layers/002.svg',
      'data/icons/iride/layers/003.svg',
      'data/icons/iride/layers/004.svg',
      'data/icons/iride/layers/005.svg',
      'data/icons/iride/layers/006.svg',
      'data/icons/iride/layers/007.svg',
      'data/icons/iride/layers/008.svg',
      'data/icons/iride/layers/009.svg',
      'data/icons/iride/layers/010.svg',
      'data/icons/iride/layers/011.svg',
      'data/icons/iride/layers/012.svg',
      'data/icons/iride/layers/013.svg',
      'data/icons/iride/layers/014.svg',
      'data/icons/iride/layers/015.svg',
      'data/icons/iride/layers/016.svg',
    ),
    command: [iride, 'build', meson.current_source_dir() / 'data' / 'icons' / 'iride', '@OUTPUT@'],
    install: true,
    install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
  )
endif

install_subdir('guide/C',
  install_dir: get_option('datadir') / 'singularity' / 'help'
)
