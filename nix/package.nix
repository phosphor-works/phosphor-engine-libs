# SPDX-FileCopyrightText: 2026 Phosphor Works Team
# SPDX-License-Identifier: LGPL-2.1-or-later
#
# The phosphor-engine-libs package: every engine library, its headers and its
# CMake package files, built with the phosphor-libs commit
# cmake/PhosphorEngineLibsDependencies.cmake pins, whose libraries the package
# includes. `withTests` builds and runs the test suite (phosphor-libs'
# included) in the sandbox, which is what the flake's `checks.<system>.tests`
# does.
{
  lib,
  stdenv,
  fetchurl,
  linkFarm,
  cmake,
  ninja,
  pkg-config,
  qt6,
  kdePackages,
  wayland,
  wayland-scanner,
  vulkan-headers,
  dbus,
  glslang,
  src,
  version,
  withTests ? false,
}:

let
  # The pinned phosphor-libs commit (cmake/PhosphorEngineLibsDependencies.cmake)
  # and the Luau and jsoncons archives that commit pins in its
  # cmake/PhosphorDependencies.cmake, with the test data of both trees when the
  # tests are built: the shader packs this tree pins, and the surface packs
  # commit that phosphor-libs pins. The sandbox has no network, so they
  # are fetched here as fixed-output derivations and handed to CMake as one
  # directory (PHOSPHOR_DEPS_ARCHIVES), each under the FILE name its pin gives
  # it. CMake checks each against the pin's hash again before unpacking it.
  # fetchurl, not fetchFromGitHub: the pin hashes the archive file itself.
  depsArchives = linkFarm "phosphor-engine-libs-deps-archives" (
    [
      {
        name = "phosphor-libs-a1f2acbbcf692b5acd57a553fe5725ad007406db.tar.gz";
        path = fetchurl {
          url = "https://github.com/phosphor-works/phosphor-libs/archive/a1f2acbbcf692b5acd57a553fe5725ad007406db.tar.gz";
          # sha256 18b940b2bbf923c4bee4aead69795478cd06a09b4821102375a0f0ad677b7327
          hash = "sha256-GLlAsrv5I8S+5K6taXlUeM0GoJtIIRAjdaDwrWd7cyc=";
        };
      }
      {
        name = "luau-0.745.tar.gz";
        path = fetchurl {
          url = "https://github.com/luau-lang/luau/archive/refs/tags/0.745.tar.gz";
          # sha256 53c22773bace6cabbabaead576fbc08d11a0317fce11a3dbf9d027dda6849248
          hash = "sha256-U8Inc7rObKu6uurVdvvAjRGgMX/OEaPb+dAn3aaEkkg=";
        };
      }
      {
        name = "jsoncons-1.10.0.tar.gz";
        path = fetchurl {
          url = "https://github.com/danielaparker/jsoncons/archive/refs/tags/v1.10.0.tar.gz";
          # sha256 c829350a2eece662beb378143e2ab1c1cbb07d703687bf168626665a8a7d8bc1
          hash = "sha256-yCk1Ci7s5mK+s3gUPiqxwcuwfXA2h78WhiZmWop9i8E=";
        };
      }
    ]
    ++ lib.optionals withTests [
      {
        name = "phosphor-shader-packs-45011e148981bfdb9ba6990786bbad9009c4bcc1.tar.gz";
        path = fetchurl {
          url = "https://github.com/phosphor-works/phosphor-shader-packs/archive/45011e148981bfdb9ba6990786bbad9009c4bcc1.tar.gz";
          # sha256 2f26ca8acb25fb64600909f95edccbbcf3c149c172a1ce35d37a850bf8c528a2
          hash = "sha256-LybKissl+2RgCQn5XtzLvPPBScFyoc4103qFC/jFKKI=";
        };
      }
      {
        name = "phosphor-surface-packs-4bfafba9a71c93d938fe081c9054b8c072245c3b.tar.gz";
        path = fetchurl {
          url = "https://github.com/phosphor-works/phosphor-shader-packs/archive/4bfafba9a71c93d938fe081c9054b8c072245c3b.tar.gz";
          # sha256 8a42208e730359c5401de467aa8bc3f63f3dfd8133d9d73c476549a264436d78
          hash = "sha256-ikIgjnMDWcVAHeRnqovD9j89/YEz2dc8R2VJomRDbXg=";
        };
      }
    ]
  );
in
stdenv.mkDerivation {
  pname = if withTests then "phosphor-engine-libs-tests" else "phosphor-engine-libs";
  inherit version src;

  nativeBuildInputs = [
    cmake
    ninja
    pkg-config
    kdePackages.extra-cmake-modules
    wayland-scanner
    # Its environment hook collects every Qt input's plugin and QML directories
    # (QtQuick, Controls, Kirigami, each in its own store path) into
    # qtWrapperArgs, which preCheck turns into the test environment.
    qt6.wrapQtAppsHook
  ];

  # Libraries and their QML modules, no applications to wrap.
  dontWrapQtApps = true;

  buildInputs = [
    qt6.qtbase
    qt6.qtdeclarative
    qt6.qtshadertools
    qt6.qtsvg
    qt6.qtwayland
    wayland
    # Qt declares QVulkanInstance only with the Vulkan headers present, and
    # phosphor-surfaces uses it when Qt has Vulkan, as nixpkgs' Qt does.
    vulkan-headers
    # Optional lookups, so the package builds the code they switch on:
    # PlasmaActivities (phosphor-workspaces) here, and in phosphor-libs
    # KGlobalAccel (phosphor-shortcuts) and Kirigami (phosphor-control's
    # tests).
    kdePackages.kglobalaccel
    kdePackages.plasma-activities
    kdePackages.kirigami
  ];

  # dbus-run-session gives each test a private session bus
  # (cmake/PhosphorTestIsolation.cmake). glslang compiles the compositor's
  # stages in the phosphor-pack-validate tests, which skip them without it.
  nativeCheckInputs = [
    dbus
    glslang
  ];

  cmakeFlags = [
    "-DCMAKE_BUILD_TYPE=Release"
    "-DBUILD_TESTING=${if withTests then "ON" else "OFF"}"
    "-DPHOSPHOR_DEPS_ARCHIVES=${depsArchives}"
    "-DKDE_INSTALL_QTPLUGINDIR=${placeholder "out"}/${qt6.qtbase.qtPluginPrefix}"
    "-DKDE_INSTALL_QMLDIR=${placeholder "out"}/${qt6.qtbase.qtQmlPrefix}"
  ];

  doCheck = withTests;
  # The tests run uninstalled, from the build tree, so nothing wraps them.
  # nixpkgs' Qt finds QML modules through NIXPKGS_QT6_QML_IMPORT_PATH and
  # plugins through QT_PLUGIN_PATH, and wrapQtAppsHook puts both only into the
  # wrapper arguments of installed programs. Export the same entries here, so
  # the tests that load QtQuick, Controls or Kirigami find them. Then the
  # offscreen platform for the GUI tests, and a writable HOME for the ones the
  # XDG sandbox does not cover.
  preCheck = ''
    for ((i = 0; i + 3 < ''${#qtWrapperArgs[@]}; i++)); do
      if [[ "''${qtWrapperArgs[i]}" == --prefix ]]; then
        case "''${qtWrapperArgs[i + 1]}" in
          NIXPKGS_QT6_QML_IMPORT_PATH | QT_PLUGIN_PATH)
            addToSearchPath "''${qtWrapperArgs[i + 1]}" "''${qtWrapperArgs[i + 3]}"
            ;;
        esac
      fi
    done
    export NIXPKGS_QT6_QML_IMPORT_PATH QT_PLUGIN_PATH
    export QT_QPA_PLATFORM=offscreen
    export HOME="$(mktemp -d)"
    export CTEST_OUTPUT_ON_FAILURE=1
  '';

  meta = {
    description = "LGPL Qt 6 window-placement engines: snap, tile and scroll engines, zones, workspaces and the engine runtime";
    homepage = "https://github.com/phosphor-works/phosphor-engine-libs";
    license = with lib.licenses; [
      lgpl21Plus
      mit
      boost
    ];
    platforms = [
      "x86_64-linux"
      "aarch64-linux"
    ];
  };
}
