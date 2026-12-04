---
name: update-repository-license
description: Apply the cisst, SAW, or dVRK licensing convention to a repository when asked to update its license texts, source SPDX headers, JSON Schema metadata, or third-party attribution.
---

# Update a repository license

Use the license choice approved for the repository. For a cisst or SAW
component offered under either agreement, use `MIT OR LicenseRef-CISST`.
Follow the established license and header convention for MIT-only repositories.
Use the local `sawTextToSpeech`, `sawRobotIO1394`, and `sawHaplyService`
checkouts as examples of the dual-license convention when available.

1. Inventory tracked license notices, package manifests, source files,
   schemas, and examples. Use `git ls-files -s` to identify symlinks and
   submodules. Edit a shared README through its canonical path. Separate
   project-authored files from imported code, meshes, and model descriptions
   before changing notices.
2. For dual-licensed code, put the full MIT text in `LICENSE` and copy the
   unmodified cisst `license.txt` to `LICENSE-CISST`. Use the applicable
   copyright holders and years. Explain in the README that recipients can
   choose either license and that `LicenseRef-CISST` refers to `LICENSE-CISST`.
3. Add `SPDX-License-Identifier: MIT OR LicenseRef-CISST` to project-authored
   source and build files, including headers, test scripts, and executable
   launch code. Preserve shebangs and existing author and copyright attribution.
   Replace superseded CISST boilerplate and remove editor modelines.
4. In JSON Schema draft 7 or later, use a top-level
   `"$comment": "SPDX-License-Identifier: MIT OR LicenseRef-CISST"`.
   Preserve any existing comment text in that string. Keep SPDX out of JSON
   and YAML configuration examples and preserve their payload when removing
   modelines. Apply the schema convention to existing schemas.
5. Give dual-licensed ROS packages separate `MIT` and `LicenseRef-CISST`
   tags in `package.xml`. Preserve any additional third-party license tags
   and document the paths they cover. Record upstream provenance and local
   changes, and ship verified upstream notices alongside redistributed assets.
   When upstream specifies only `BSD`, retain that wording until the variant
   is verified.
6. Run `git diff --check`, verify SPDX coverage and manifest tags, parse
   changed schemas and manifests, and compare configuration payloads.
   Build affected packages when their dependencies are available and verify
   any installed notices that changed.
