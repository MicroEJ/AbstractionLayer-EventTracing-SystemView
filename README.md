<!--
	Markdown
-->

![ARCH](https://shields.microej.com/endpoint?url=https://repository.microej.com/packages/badges/arch_8.3.json)

# Trace and Core Engine Monitoring Abstraction Layers for SystemView

# Overview

MicroEJ C module: LLTRACE SystemView and LLMJVM_MONITOR SystemView.

This module implements the `LLTRACE` and `LLMJVM_MONITOR` Low Level APIs for a MicroEJ VEE Port with [SystemView](https://www.segger.com/products/development-tools/systemview/) integrated.

`LLTRACE` and `LLMJVM_MONITOR` implementations are required to use the `Event Tracing` with the `Trace` API, see the related documentation:

- [Event Tracing Library](https://docs.microej.com/en/latest/ApplicationDeveloperGuide/trace.html)
- [Event Tracing: VEE Port Installation](https://docs.microej.com/en/latest/VEEPortingGuide/veePortTrace.html#vee-event-tracing)
- [SystemView MicroEJ documentation](https://docs.microej.com/en/latest/VEEPortingGuide/systemView.html)

See also the MicroEJ documentation for a description of the `LLTRACE` and `LLMJVM_MONITOR` functions:

- [LLTRACE: Trace](https://docs.microej.com/en/latest/VEEPortingGuide/appendix/llapi.html#lltrace-trace)
- [LLMJVM_MONITOR: Core Engine Monitoring](https://docs.microej.com/en/latest/VEEPortingGuide/appendix/llapi.html#llmjvm-monitor-core-engine-monitoring)

This implementation has a configuration file, [LLTRACE_sysview_configuration.h](inc/LLTRACE_sysview_configuration.h).


# Usage

1. These sources can be included in the VEE Port with the method you prefer, by using this repository as a submodule or by doing a copy of the sources in the VEE Port repository.

2. The configuration file `LLTRACE_sysview_configuration.h` stores default values of the abstraction layer configuration. If you want to update a configuration, please edit or create the file `veeport_configuration.h` and set the desired value. This setting overwrites the content of `LLTRACE_sysview_configuration.h`. If your VEE Port does not print logs using printf, the trace redirection macro `LLTRACE_SYSVIEW_LOG` can be updated in `veeport_configuration.h`.


# Requirements

N/A

# Validation

Here is a non exhaustive list of tested environments:

- Hardware
  - STMicroelectronics STM32U5G9 custom board.
- Compilers / Integrated Development Environments:
  - IAR Embedded Workbench 9.60.4
- SEGGER SystemView versions:
  - V3.58
  - V3.60e

# MISRA Compliance

This implementation is MISRA-compliant (MISRA C:2012) with some noted exception.
It has been verified with Cppcheck v2.19. Here is the list of deviations from MISRA standard:

| Deviation  | Category | Justification                                                                |
|:----------:|:--------:|:-----------------------------------------------------------------------------|
|  Rule 8.4  | Required | A compatible declaration is defined in headers provided by the VEE Port.     |
|  Rule 8.7  | Advisory | API function, external linkage mandatory.                                    |
|  Rule 8.9  | Advisory | Define here for code readability even if it called once in this file.        |
|  Rule 11.4 | Advisory | The LLTRACE LLAPI identifies an event group with an `int32_t`, which holds the address of its SystemView module. |
|  Rule 11.6 | Required | The addresses that the Core Engine gives as `void *` are recorded as 32-bit SystemView event values. |
|  Rule 17.7 | Required | The use of returned values of debug traces is not necessary                  |
|  Rule 21.6 | Required | The Standard Library input/output is only used for debug purpose by default. |

# Dependencies

- MicroEJ Architecture `8.x` or higher.
- SEGGER SystemView V3.58 or higher.
- C module com.microej.clibrary.thirdparty.systemview `2.0.0` or higher.

# Source

N/A

# Restrictions

None.

---
_Copyright 2017-2026 MicroEJ Corp. All rights reserved._
_Use of this source code is governed by a BSD-style license that can be found with this software._
