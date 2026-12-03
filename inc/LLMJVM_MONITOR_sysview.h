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

#ifndef LLMJVM_MONITOR_SYSVIEW_H
#define LLMJVM_MONITOR_SYSVIEW_H

// -----------------------------------------------------------------------------
// Includes
// -----------------------------------------------------------------------------

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// -----------------------------------------------------------------------------
// Defines
// -----------------------------------------------------------------------------

/**
 * @brief Indicates that this input parameter of the function is not used.
 */
#define LLMJVM_MONITOR_UNUSED(x)          ((void)(x))

// -----------------------------------------------------------------------------
// Public functions
// -----------------------------------------------------------------------------

/**
 * @brief This function is part of the link between MicroEJ and SYSVIEW.
 * Called from SystemView when asked by the host, it uses SYSVIEW
 * functions to send the entire task list to the host.
 * It is typically set to <code>pfSendTaskList</code> of the <code>SYSVIEW_X_OS_TraceAPI</code> structure.
 * };
 */
void LLMJVM_MONITOR_SYSTEMVIEW_send_task_list(void);

// -----------------------------------------------------------------------------
// End
// -----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif
#endif // LLMJVM_MONITOR_SYSVIEW_H
