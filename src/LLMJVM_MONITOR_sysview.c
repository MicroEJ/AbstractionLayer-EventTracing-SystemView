/*
 * C
 *
 * Copyright 2017-2026 MicroEJ Corp. All rights reserved.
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

// -----------------------------------------------------------------------------
// Includes
// -----------------------------------------------------------------------------

#include <LLMJVM_MONITOR_impl.h>
#include <MJVM_MONITOR.h>
#include <LLTRACE.h>
#include <SEGGER_SYSVIEW.h>
#include <string.h>
#include "LLMJVM_MONITOR_sysview.h"
#include "LLTRACE_sysview_configuration.h"

// -----------------------------------------------------------------------------
// Defines
// -----------------------------------------------------------------------------

/**
 * @brief Name of the MICROEJ VEE event group, allows SystemView to identify events with
 * the description file SYSVIEW_MicroEJ.txt .
 */
#define MICROEJ_VEE_EVENT_GROUP_NAME "MicroEJ"

/**
 * @brief The maximum number of event types available for the MicroEJ event group.
 */
#define MICROEJ_VEE_EVENT_GROUP_NB (2u)

/**
 * @brief UID for the GC thread (0 is not used by any thread).
 */
#define THREAD_GC_UID (0xFF)

#define THREAD_GC_NAME "GC"

/**
 * @brief Max Thread priority + 1.
 */
#define THREAD_GC_PRIORITY (11)

/**
 * @brief List of the IDs that can be sent in the MicroEJ event group.
 */
#define apiID_ALLOCATE                          (0u)
#define apiID_EXCEPTION                         (1u)

/**
 * @brief Maximum amount of MICROEJ VEE tasks data to store simultaneously.
 */
#define MICROEJ_VEE_MAX_TASK_NB 50

// -----------------------------------------------------------------------------
// Private Global Variables
// -----------------------------------------------------------------------------

/**
 * @brief Structure to associate a thread_id (int) to a thread_name (string).
 */
typedef struct {
	int32_t thread_id;
	char thread_name[MICROEJ_TRACE_MAX_THREAD_NAME_LENGTH];
} thread_id_and_name;

/**
 * @brief Thread name string stored in global to not loose the information on the stack.
 */
static thread_id_and_name thread_name_table[MICROEJ_VEE_MAX_TASK_NB] = { 0 };

/**
 * @brief ID of the MicroEJ event group.
 */
static int32_t microej_vee_event_group_id = 0;

// -----------------------------------------------------------------------------
// Private functions
// -----------------------------------------------------------------------------

/**
 * @brief Provides an index in the table thread_name_table to store the thread_name string.
 * After MICROEJ_VEE_MAX_TASK_NB registration, the table loops to erase the oldest registration (FIFO).
 *
 * @param thread_id The Thread ID of a task
 * @return int32_t The index of the table thread_name_table
 */
static int32_t get_thread_name_index(int32_t thread_id) {
	// Amount of thread reserved no allocated in the stack to save data.
	static int32_t thread_reserved_nb = 0;

	// Check first if the id is already registered
	int32_t index = -1;
	for (int i = 0; i < MICROEJ_VEE_MAX_TASK_NB; i++) {
		if (thread_name_table[i].thread_id == thread_id) {
			index = i;
			break;
		}
	}

	// If thread_id not found, give the first empty slot
	// (empty = thread_id set to 0, this can be an issue if a real id equals 0)
	if (0 > index) {
		for (int i = 0; i < MICROEJ_VEE_MAX_TASK_NB; i++) {
			if (0 == thread_name_table[i].thread_id) {
				index = i;
				thread_name_table[index].thread_id = thread_id;
				thread_reserved_nb++;
				break;
			}
		}
	}

	// If the ID does not exist and the Table is full, we erase the oldest registration.
	// (oldest = thread_reserved_nb % MICROEJ_VEE_MAX_TASK_NB)
	if (0 > index) {
		index = thread_reserved_nb % MICROEJ_VEE_MAX_TASK_NB;
		thread_name_table[index].thread_id = thread_id;
		thread_reserved_nb++;
	}
	return index;
}

/**
 * @brief Sends thread info to SYSVIEW.
 */
static void LLMJVM_MONITOR_SYSTEMVIEW_send_thread_info(int32_t thread_id) {
	// Thread info structure no allocated in the stack to save data.
	static SEGGER_SYSVIEW_TASKINFO sysview_thread_info;

	MJVM_MONITOR_thread_info_t thread_info;
	int32_t table_index = get_thread_name_index(thread_id);
	int32_t result;

	result = MJVM_MONITOR_get_thread_info(thread_id, &thread_info,
	                                      thread_name_table[table_index].thread_name,
	                                      sizeof(thread_name_table[table_index].thread_name));
	if (result == MJVM_MONITOR_OK) {
		// cppcheck-suppress [misra-c2012-17.7]: This return value does not require checking, there is no chaining.
		memset(&sysview_thread_info, 0, sizeof(sysview_thread_info));
		sysview_thread_info.TaskID = (U32)thread_id;
		sysview_thread_info.sName = thread_name_table[table_index].thread_name;
		sysview_thread_info.Prio = (U32)thread_info.priority;
		sysview_thread_info.StackBase = (U32)0;
		if (thread_info.max_stack_usage == -1) {
			thread_info.max_stack_usage = 0;
		}
		sysview_thread_info.StackSize = thread_info.max_stack_usage;
		sysview_thread_info.IsMicroEJThread = 1;
		SEGGER_SYSVIEW_SendTaskInfo(&sysview_thread_info);
	}
}

static void LLMJVM_MONITOR_SYSTEMVIEW_send_gc_thread_info(void) {
	// Declare the GC as a task
	SEGGER_SYSVIEW_TASKINFO taskInfo;
	// cppcheck-suppress [misra-c2012-17.7]: This return value does not require checking, there is no chaining.
	memset(&taskInfo, 0, sizeof(taskInfo));
	taskInfo.TaskID = (U32)THREAD_GC_UID;
	taskInfo.sName = THREAD_GC_NAME;
	taskInfo.Prio = THREAD_GC_PRIORITY;
	taskInfo.StackBase = (U32)0;
	taskInfo.StackSize = 0;
	taskInfo.IsMicroEJThread = 1;
	SEGGER_SYSVIEW_SendTaskInfo(&taskInfo);
}

void LLMJVM_MONITOR_SYSTEMVIEW_send_task_list(void) {
	int32_t java_threads_ids[MICROEJ_TRACE_MAX_NB_THREADS];
	int32_t nb_java_threads = MJVM_MONITOR_get_threads_ids(java_threads_ids, MICROEJ_TRACE_MAX_NB_THREADS);

	// Declare all the threads
	while (--nb_java_threads >= 0) {
		LLMJVM_MONITOR_SYSTEMVIEW_send_thread_info(java_threads_ids[nb_java_threads]);
	}

	LLMJVM_MONITOR_SYSTEMVIEW_send_gc_thread_info();
}

// -----------------------------------------------------------------------------
// Public functions
// -----------------------------------------------------------------------------

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_initialize(bool auto_start) {
	if (auto_start == true) {
		LLTRACE_start();
	}

	// Declare the MicroEJ event group to categorize events sent by the MICROEJ VEE.
	microej_vee_event_group_id = LLTRACE_declare_event_group(MICROEJ_VEE_EVENT_GROUP_NAME, MICROEJ_VEE_EVENT_GROUP_NB);

	SEGGER_SYSVIEW_OnTaskCreate(THREAD_GC_UID);
	LLMJVM_MONITOR_SYSTEMVIEW_send_gc_thread_info();
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_shutdown(void) {
	// Nothing to do
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_thread_create(int32_t thread_id) {
	SEGGER_SYSVIEW_OnTaskCreate(thread_id);
	LLMJVM_MONITOR_SYSTEMVIEW_send_thread_info(thread_id);
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_thread_modified(int32_t thread_id) {
	LLMJVM_MONITOR_SYSTEMVIEW_send_thread_info(thread_id);
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_thread_state_changed(int32_t thread_id, MJVM_MONITOR_state_t new_state) {
	switch (new_state) {
	case MJVM_MONITOR_STATE_READY:
	{
		SEGGER_SYSVIEW_OnTaskStartReady(thread_id);
		break;
	}
	case MJVM_MONITOR_STATE_RUNNING:
	{
		SEGGER_SYSVIEW_setCurrentMicroEJTask(thread_id);
		SEGGER_SYSVIEW_OnTaskStartExec(thread_id);
		break;
	}
	case MJVM_MONITOR_STATE_WAITING:
	case MJVM_MONITOR_STATE_MONITOR_QUEUED:
	{
		SEGGER_SYSVIEW_OnTaskStopReady(thread_id, new_state);
		break;
	}
	case MJVM_MONITOR_STATE_TERMINATED:
	{
		LLMJVM_MONITOR_SYSTEMVIEW_send_thread_info(thread_id);
		SEGGER_SYSVIEW_OnTaskStopExec();
		break;
	}
	default:
	{
		// Do nothing.
		break;
	}
	}
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_idle(void) {
	// MicroEJ IDLE event is only sent when used without any RTOS.
	// Otherwise it is the only responsibility of the RTOS to send this event.
	if (!MICROEJ_TRACE_OVER_RTOS) {
		SEGGER_SYSVIEW_OnIdle();
	}
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_gc_start(int32_t current_thread_id) {
	LLMJVM_MONITOR_UNUSED(current_thread_id);
	SEGGER_SYSVIEW_OnTaskStartExec(THREAD_GC_UID);
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_gc_stop(int32_t current_thread_id) {
	SEGGER_SYSVIEW_OnTaskStartExec(current_thread_id);
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_allocate(void *type, int32_t size, void *method, void *instruction_address,
                                     int32_t total_memory, int32_t free_memory, bool immortal) {
	LLMJVM_MONITOR_UNUSED(type);
	LLMJVM_MONITOR_UNUSED(method);
	LLMJVM_MONITOR_UNUSED(instruction_address);
	LLMJVM_MONITOR_UNUSED(immortal);
	if (MICROEJ_TRACE_ENABLE_ALLOCATIONS) {
		int32_t used_memory = total_memory - free_memory;
		LLTRACE_record_event_u32x3(microej_vee_event_group_id, apiID_ALLOCATE,
		                           (U32)size, (U32)free_memory, (U32)used_memory);
	}
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_exception(void *exception_type, void *throw_method, void *throw_instruction_address,
                                      void *catch_method, void *catch_instruction_address, const char *message) {
	LLMJVM_MONITOR_UNUSED(message);
	if (MICROEJ_TRACE_ENABLE_EXCEPTIONS) {
		LLTRACE_record_event_u32x5(microej_vee_event_group_id, apiID_EXCEPTION,
		                           (U32)exception_type,
		                           (U32)throw_method,
		                           (U32)throw_instruction_address,
		                           (U32)catch_method,
		                           (U32)catch_instruction_address);
	}
}

// -----------------------------------------------------------------------------
// Events without a SystemView representation
//
// The empty definitions below replace the default implementation of the Architecture, which prints each event on
// the standard output.
// -----------------------------------------------------------------------------

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_gc_phase(int32_t current_thread_id, int32_t phase_id) {
	LLMJVM_MONITOR_UNUSED(current_thread_id);
	LLMJVM_MONITOR_UNUSED(phase_id);
	// The GC is shown as a single task, between on_gc_start and on_gc_stop.
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_invoke_method(void *method) {
	LLMJVM_MONITOR_UNUSED(method);
	// No SystemView representation.
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_return_method(void *method) {
	LLMJVM_MONITOR_UNUSED(method);
	// No SystemView representation.
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_quota_reset(int32_t context_id, int32_t quota) {
	LLMJVM_MONITOR_UNUSED(context_id);
	LLMJVM_MONITOR_UNUSED(quota);
	// No SystemView representation.
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_quota_reached(int32_t context_id) {
	LLMJVM_MONITOR_UNUSED(context_id);
	// No SystemView representation.
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_quantum_counters_reset(void) {
	// No SystemView representation.
}

// See the header file for the function documentation
void LLMJVM_MONITOR_IMPL_on_thread_added_to_context(int32_t thread_id, int32_t context_id) {
	LLMJVM_MONITOR_UNUSED(thread_id);
	LLMJVM_MONITOR_UNUSED(context_id);
	// No SystemView representation.
}

// -----------------------------------------------------------------------------
// End
// -----------------------------------------------------------------------------
