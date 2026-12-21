# cisst

[![Documentation Status](https://readthedocs.org/projects/cisst/badge/?version=main)](https://cisst.readthedocs.io/en/latest/?badge=main)
[![Ubuntu 22.04](https://github.com/jhu-cisst/cisst/actions/workflows/ubuntu-22.04.yml/badge.svg)](https://github.com/jhu-cisst/cisst/actions/workflows/ubuntu-22.04.yml)
[![Ubuntu 24.04](https://github.com/jhu-cisst/cisst/actions/workflows/ubuntu-24.04.yml/badge.svg)](https://github.com/jhu-cisst/cisst/actions/workflows/ubuntu-24.04.yml)
[![macOS 15](https://github.com/jhu-cisst/cisst/actions/workflows/macos-15.yml/badge.svg)](https://github.com/jhu-cisst/cisst/actions/workflows/macos-15.yml)
[![Windows Latest](https://github.com/jhu-cisst/cisst/actions/workflows/windows-latest.yml/badge.svg)](https://github.com/jhu-cisst/cisst/actions/workflows/windows-latest.yml)
[![Windows MSYS2](https://github.com/jhu-cisst/cisst/actions/workflows/windows-msys2.yml/badge.svg)](https://github.com/jhu-cisst/cisst/actions/workflows/windows-msys2.yml)

The `cisst` package is a collection of libraries designed to ease the development of computer assisted intervention systems. It contains components for robotics, stereo vision, multitasking, real-time control, and mathematical/numerical utilities.

## Documentation

Comprehensive documentation, including guides for installation and compilation, is hosted on Read the Docs:

👉 **[https://cisst.readthedocs.io/](https://cisst.readthedocs.io/)**

Qt builds fetch EigenQt by default if CMake cannot find an installed package.
Set `CISST_FETCH_EIGENQT=OFF` to require a local installation.
C++ tests require an installed CppUnit package when `CISST_BUILD_TESTS=ON`.

When CMake finds Qt and detects Graphviz via pkg-config,
it enables the QtNodes component viewer and `CISST_FETCH_QTNODES` by default.
CMake looks for an installed QtNodes package before fetching it.
The source build
uses the same Qt major version and shared/static setting as cisst.
`CISST_QTNODES_GIT_REPOSITORY` and `CISST_QTNODES_GIT_TAG` select the repository
and revision; the default revision is pinned. For a local checkout, set
`FETCHCONTENT_SOURCE_DIR_QTNODES` to its absolute path. With
`CISST_FETCH_QTNODES=OFF`, an installed QtNodes package is required.

## Contact & Support

To ask questions or get help with the `cisst` package:
- Subscribe to the mailing list: [erc-cisst-devel@lists.johnshopkins.edu](mailto:erc-cisst-devel@lists.johnshopkins.edu) (non-JHU users can subscribe by sending an email to `sympa@lists.johnshopkins.edu` with the body `SUBSCRIBE erc-cisst-devel <your-first-name> <your-last-name>`).
- View the [JHU LCSR Software Index](http://jhu-lcsr.github.io/software/) for related projects.

## License

You may use cisst under either the [MIT License](LICENSE) or the
[CISST Software License Agreement](LICENSE-CISST), at your option.
`LicenseRef-CISST` in source headers refers to `LICENSE-CISST`.

Files with their own license notices are governed by those notices.
The `share` submodule retains the notices for its own assets.
