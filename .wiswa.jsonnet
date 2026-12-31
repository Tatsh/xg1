{
  uses_user_defaults: true,
  project_name: 'xg1',
  project_type: 'c++',
  version: '0.0.0',
  description: 'Reconstructed source of Extreme-G for Nintendo 64.',
  keywords: ['decompilation', 'extreme-g', 'game', 'nintendo 64', 'reverse engineering'],
  repository_uri: '',
  want_tests: false,
  want_winget: false,

  local c_sources = std.join(' ', [
    "'src/common/*.c'",
    "'src/common/*.h'",
    "'src/common/libultra/gu/*.c'",
    "'src/common/libultra/include/*.h'",
    "'src/common/libultra/libc/*.c'",
    "'src/n64/*.c'",
    "'src/n64/*.h'",
    "'src/n64/libultra/audio/*.c'",
    "'src/n64/libultra/audio/*.h'",
    "'src/n64/libultra/gu/*.c'",
    "'src/n64/libultra/include/*.h'",
    "'src/n64/libultra/io/*.c'",
    "'src/n64/libultra/io/*.h'",
    "'src/n64/libultra/libc/*.c'",
    "'src/n64/libultra/os/*.c'",
    "'src/n64/libultra/vi/*.c'",
    "'tools/*.cpp'",
    "'tools/*.h'",
  ]),
  local format_sources = 'git ls-files --cached --others --exclude-standard -z -- %s | xargs -0 -r clang-format' % c_sources,
  clang_format_args: '$(git ls-files %s)' % c_sources,
  clang_format+: {
    IncludeBlocks: 'Regroup',
    IncludeCategories: [
      {
        CaseSensitive: true,
        Priority: 1,
        Regex: '^<(assert|ctype|errno|fcntl|float|inttypes|limits|locale|math|setjmp|signal|stdarg|stdbool|stddef|stdint|stdio|stdlib|string|strings|sys/[a-z_]+|time|unistd)\\.h>$',
      },
      { CaseSensitive: true, Priority: 1, Regex: '^<[a-z_]+>$' },
      { CaseSensitive: true, Priority: 2, Regex: '^<' },
      { CaseSensitive: true, Priority: 3, Regex: '^"' },
    ],
    ReflowComments: true,
  },

  local presets = ['default', 'n64-us', 'n64-us-libdragon'],
  cmake_presets+: {
    version: 6,
    configurePresets: [
      {
        binaryDir: '${sourceDir}/build/${presetName}',
        cacheVariables: { CMAKE_EXPORT_COMPILE_COMMANDS: 'ON' },
        generator: 'Ninja',
        name: 'default',
      },
      {
        cacheVariables: { CMAKE_TOOLCHAIN_FILE: '${sourceDir}/cmake/n64-gcc-toolchain.cmake' },
        generator: 'Unix Makefiles',
        inherits: 'default',
        name: 'n64-us',
      },
      {
        cacheVariables: { CMAKE_TOOLCHAIN_FILE: '${sourceDir}/cmake/n64-libdragon-toolchain.cmake' },
        generator: 'Ninja',
        inherits: 'default',
        name: 'n64-us-libdragon',
      },
    ],
    buildPresets: [{ configurePreset: name, name: name } for name in presets],
  },
  cmake_user_presets: { version: 6, configurePresets: [] },

  shared_ignore+: ['*.n64', '*.v64', '*.z64', '__pycache__/'],
  package_json+: {
    homepage:: null,
    repository:: null,
    prettier+: { reorderKeys:: null },
    cspell+: {
      ignorePaths+: [
        '.claude/worktrees/**',
        '3rdparty/**',
        'libdragon/data/**',
        'docs/*.tags',
        'rom/us/image.s',
        'rom/us/*.ld',
      ],
    },
    'markdownlint-cli2'+: {
      gitignore: '.gitignore',
      ignores: ['.claude/worktrees/**', '.wiswa-ci/**', '3rdparty/**'],
    },
    scripts+: {
      build: 'cmake --preset default && cmake --build --preset default',
      'check-formatting': format_sources + ' --dry-run --Werror && prettier --check . && markdownlint-cli2 --config package.json --configPointer /markdownlint-cli2',
      format: format_sources + ' -i && prettier --write . && markdownlint-cli2 --config package.json --configPointer /markdownlint-cli2 --fix',
      qa: 'yarn check-spelling && yarn check-formatting',
    },
  },
  pre_commit_config+: { exclude: '^(3rdparty|libdragon/data)/' },
  gitattributes+: ['/libdragon/data/** linguist-generated'],
  prettierignore+: ['/libdragon/data/'],
  // The host tools under tools/ need these packages to build. The cartridge builds do not use
  // vcpkg.
  vcpkg+: {
    dependencies: [
      { host: true, name: 'argparse' },
      { host: true, name: 'fmt' },
      { host: true, name: 'nlohmann-json' },
      { host: true, name: 'spdlog' },
      { host: true, name: 'zlib' },
    ],
  },
  vscode+: {
    c_cpp: {
      configurations: [{
        cStandard: 'c89',
        compilerArgs: ['-mabi=32', '-mips2', '-mfp32', '-G0', '-mno-abicalls', '-fno-pic'],
        compilerPath: 'mips64-libdragon-elf-gcc',
        includePath: [
          '${workspaceFolder}/src',
          '${workspaceFolder}/src/n64',
          '${workspaceFolder}/src/common',
          '${workspaceFolder}/src/n64/libultra/include',
          '${workspaceFolder}/src/common/libultra/include',
          '${workspaceFolder}/src/n64/libultra/drafts/audio',
        ],
        intelliSenseMode: 'linux-gcc-x86',
        name: 'N64',
      }],
      version: 4,
    },
    settings+: {
      'C_Cpp.files.exclude': { '**/.wiswa-ci': true },
      'C_Cpp.default.configurationProvider':: null,
      'cmake.useCMakePresets': 'always',
      'files.associations'+: { '*.h': 'c' },
      'files.watcherExclude': { '**/.wiswa-ci/**': true },
      'search.exclude': { '**/.wiswa-ci': true },
    },
  },
}
