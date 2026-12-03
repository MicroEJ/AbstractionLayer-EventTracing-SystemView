# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [3.3.0] - 2026-12-02

### Changed

- Move the C sources and the SystemView description file from `src/main/c` to the `inc`, `src` and `systemview` folders at the root of the repository.

### Fixed

- Fix the Core Engine events without a SystemView representation (GC phases, method invocations, quotas) that the default implementation printed on the standard output.
- Fix the MISRA C:2012 findings of the cppcheck analysis.

## [3.2.0] - 2025-10-16

### Changed

- Update `LLTRACE_sysview_configuration.h` to be compliant with `veeport_configuration.h` from the VEE Port template to override default settings.
- Update the dependency to the C module `com.microej.clibrary.thirdparty.systemview` to the version 2.0.0.
- Update sources with MISRA-2012 static code analysis.
- Update the repository organization to match with the C module template 1.0.0.
- Apply Uncrustify code formatting.

### Fixed

- Fix the decoding of Allocate and Exception events by SystemView.
- Fix missing task names issue during SystemView live analysis.

## [3.1.0] - 2023-07-17

### Changed

- Update license terms to latest MicroEJ Corp. BSD-style license.

## [3.0.0] - 2023-04-28

### Changed

- Update implementation to be compatible with Trace C library 2.0.0 provided by MicroEJ Architecture 8.0.0.

## [2.2.0] - 2022-04-28

### Changed

- Change license terms to MicroEJ Corp. BSD-style license.

## [2.1.2] - 2021-09-29

### Fixed

- Add and clean CCO tracking tags.

## [2.1.1] - 2020-12-03

- Use systemview-1.3.1 with BSD license.

## [2.1.0] - 2020-07-30

### Changed

- Improve MicroEJ thread rendering in SystemView client.

## [2.0.2] - 2019-06-11

### Fixed

- User events cannot be referenced.
- Ensure MicroEJ Core events don't overlap RTOS events.

## [2.0.1] - 2018-07-05

### Fixed

- Remove useless include ("time_hardware_timer.h") in LLMJVM_MONITOR_sysview.c file.

## [2.0.0] - 2018-02-21

### Added

- Share in a dedicated CCO.

## [1.1.1] - 2017-06-21

### Fixed

- Fix `WAIT\_FOR\_SYSVIEW\_CONNECTION` that does not wait.

## [1.1.0] - 2017-06-13

### Added

- Add `WAIT\_FOR\_SYSVIEW\_CONNECTION` define to wait for a connection of the SystemView Application.
- LLMJVM_MONITOR simplification.

## [1.0.0] - 2017-06-02

### Added

- Initial revision.

---

_Copyright 2017-2026 MicroEJ Corp. All rights reserved._
_Use of this source code is governed by a BSD-style license that can be found with this software._
