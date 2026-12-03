/*
 * C
 *
 * Copyright 2018-2026 MicroEJ Corp. All rights reserved.
 * Use of this source code is governed by a BSD-style license that can be found with this software.
 *
 * Build: 7E4D1F7C
 */

/**
 * @file
 * @brief MicroEJ Trace library low level API
 * @author MicroEJ Developer Team
 * @version 3.3.0
 */

#ifndef LLTRACE_SYSVIEW_CONFIG_H
#define LLTRACE_SYSVIEW_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

// -----------------------------------------------------------------------------
// Includes
// -----------------------------------------------------------------------------

// Include VEE Port User configuration file
#if defined __has_include
	#if __has_include("veeport_configuration.h")
		#include "veeport_configuration.h"
	#endif // __has_include("veeport_configuration.h")
#else
// Ensure 'veeport_configuration.h' exists in your project for custom configurations.
	#include "veeport_configuration.h"
#endif // defined __has_include

// -----------------------------------------------------------------------------
// Defines
// -----------------------------------------------------------------------------

/**
 * @brief Defines the standard output log redirection. The default value used is printf
 */
#ifndef LLTRACE_SYSVIEW_LOG
// cppcheck-suppress [misra-c2012-21.6]: Used only to debug with printf.
#include <stdio.h>
#define LLTRACE_SYSVIEW_LOG                         printf
#endif

/**
 * @brief Defines the maximum size in characters of MicroEJ threads (extra characters will not be displayed).
 */
#ifndef MICROEJ_TRACE_MAX_THREAD_NAME_LENGTH
#define MICROEJ_TRACE_MAX_THREAD_NAME_LENGTH        (32)
#endif

/**
 * @brief Defines the maximum number of MicroEJ threads infos structures.
 * If there are more threads, only the address will be displayed in SystemView.
 */
#ifndef MICROEJ_TRACE_MAX_NB_THREADS
#define MICROEJ_TRACE_MAX_NB_THREADS                (16)
#endif

/**
 * @brief Specifies if MicroEJ trace is used over RTOS traces or not.
 */
#ifndef MICROEJ_TRACE_OVER_RTOS
#define MICROEJ_TRACE_OVER_RTOS                     (1)
#endif

/**
 * @brief Enables/Disables MicroEJ Object Allocations events.
 */
#ifndef MICROEJ_TRACE_ENABLE_ALLOCATIONS
#define MICROEJ_TRACE_ENABLE_ALLOCATIONS            (0)
#endif

/**
 * @brief Enables/Disables MicroEJ Exception events.
 */
#ifndef MICROEJ_TRACE_ENABLE_EXCEPTIONS
#define MICROEJ_TRACE_ENABLE_EXCEPTIONS             (1)
#endif

/**
 * @brief Defines the offset for MicroEJ trace events. This offset must not overlap with RTOS specific events if any.
 */
#ifndef MICROEJ_TRACE_API_ID_OFFSET
#define MICROEJ_TRACE_API_ID_OFFSET                 (500u)
#endif

/**
 * @brief Defines the maximum number of SYSVIEW modules for MicroEJ events.
 */
#ifndef MICROEJ_TRACE_MAX_NB_MODULES
#define MICROEJ_TRACE_MAX_NB_MODULES                (8)
#endif

/**
 * @brief Defines the maximum length of a module description.
 */
#ifndef MICROEJ_TRACE_MAX_MODULE_DESCRIPTION_LENGTH
#define MICROEJ_TRACE_MAX_MODULE_DESCRIPTION_LENGTH (16U)
#endif

/**
 * @brief Defines the prefix to add to the module description
 */
#ifndef MICROEJ_TRACE_MODULE_DESCRIPTION_PREFIX
#define MICROEJ_TRACE_MODULE_DESCRIPTION_PREFIX     ("M=")
#endif

/**
 * @brief Enables/Disables MicroEJ trace wait until SystemView host application is connected.
 */
#ifndef MICROEJ_TRACE_WAIT_FOR_SYSVIEW_CONNECTION
#define MICROEJ_TRACE_WAIT_FOR_SYSVIEW_CONNECTION   (0)
#endif

// -----------------------------------------------------------------------------
// End
// -----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif
#endif //LLMJVM_MONITOR_SYSVIEW_CONFIG_H
