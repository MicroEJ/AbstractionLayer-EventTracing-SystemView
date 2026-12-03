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

#include <LLTRACE_impl.h>
#include <SEGGER_SYSVIEW.h>
#include <string.h>
#include <stdbool.h>
#include "LLTRACE_sysview_configuration.h"

// -----------------------------------------------------------------------------
// Defines
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Private Global Variables
// -----------------------------------------------------------------------------

/**
 * @brief Offset of the next free group in LLTRACE_modules
 */
// cppcheck-suppress [misra-c2012-8.9]: Cannot be allocated in the stack and must be initialized once.
static int32_t LLTRACE_next_free_module_offset = 0;
static bool LLTRACE_started = false;

// -----------------------------------------------------------------------------
// Public functions
// -----------------------------------------------------------------------------

// See the header file for the function documentation
// cppcheck-suppress [misra-c2012-8.7]: API function, external linkage mandatory.
void LLTRACE_IMPL_start(void) {
	if (MICROEJ_TRACE_WAIT_FOR_SYSVIEW_CONNECTION) {
		if (SEGGER_SYSVIEW_isConnected() == 0) {
			// cppcheck-suppress [misra-c2012-17.7]: The use of returned values of debug traces is not necessary.
			LLTRACE_SYSVIEW_LOG("Wait for SystemView Application Connection...\n");
			while (SEGGER_SYSVIEW_isConnected() == 0) {
				// wait
			}
			// cppcheck-suppress [misra-c2012-17.7]: The use of returned values of debug traces is not necessary.
			LLTRACE_SYSVIEW_LOG("SystemView Application Connected.\n");
		}
	}
	LLTRACE_started = true;
}

// See the header file for the function documentation
// cppcheck-suppress [misra-c2012-8.7]: API function, external linkage mandatory.
void LLTRACE_IMPL_stop(void) {
	if (!MICROEJ_TRACE_OVER_RTOS) {
		SEGGER_SYSVIEW_Stop();
	}
	LLTRACE_started = false;
}

// See the header file for the function documentation
bool LLTRACE_IMPL_is_started(void) {
	return LLTRACE_started;
}

// See the header file for the function documentation
int32_t LLTRACE_IMPL_declare_event_group(const char *group_name, int32_t nb_events) {
	// It is not allocated in the stack to save data.
	static SEGGER_SYSVIEW_MODULE LLTRACE_modules[MICROEJ_TRACE_MAX_NB_MODULES];
	// It is not allocated in the stack to save data.
	static char *LLTRACE_module_names[MICROEJ_TRACE_MAX_NB_MODULES][MICROEJ_TRACE_MAX_MODULE_DESCRIPTION_LENGTH];

	int32_t result = -1;

	int32_t module_offset = LLTRACE_next_free_module_offset;
	if (module_offset < MICROEJ_TRACE_MAX_NB_MODULES) {
		SEGGER_SYSVIEW_MODULE *module = &LLTRACE_modules[module_offset];
		char *module_description = (char *)&LLTRACE_module_names[module_offset];

		// Increment pointer for the next group declaration
		++LLTRACE_next_free_module_offset;

		// Initialize the module description: "M="+group_name
		// cppcheck-suppress [misra-c2012-17.7]: This return value does not require checking, there is no chaining.
		strcpy(module_description, MICROEJ_TRACE_MODULE_DESCRIPTION_PREFIX);
		// cppcheck-suppress [misra-c2012-17.7]: This return value does not require checking, there is no chaining
		strncpy(&module_description[sizeof(MICROEJ_TRACE_MODULE_DESCRIPTION_PREFIX) - 1U], group_name,
		        MICROEJ_TRACE_MAX_MODULE_DESCRIPTION_LENGTH - (sizeof(MICROEJ_TRACE_MODULE_DESCRIPTION_PREFIX) - 1U));
		module_description[MICROEJ_TRACE_MAX_MODULE_DESCRIPTION_LENGTH - 1U] = '\0';
		module->sModule = module_description;

		module->NumEvents = nb_events;
		module->EventOffset = 0; //set by SystemView
		module->pfSendModuleDesc = NULL;
		module->pNext = NULL; // set by SystemView

		SEGGER_SYSVIEW_RegisterModule(module);
		result = (int32_t)module;
	} else {
		// No free module description, return -1.
	}
	return result;
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_void(int32_t group_id, int32_t event_id) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordVoid(module->EventOffset + (U32)event_id);
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_u32(int32_t group_id, int32_t event_id, uint32_t value0) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordU32(module->EventOffset + (U32)event_id, value0);
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_u32x2(int32_t group_id, int32_t event_id, uint32_t value1, uint32_t value2) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordU32x2(module->EventOffset + (U32)event_id, value1, value2);
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_u32x3(int32_t group_id, int32_t event_id, uint32_t value1, uint32_t value2,
                                     uint32_t value3) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordU32x3(module->EventOffset + (U32)event_id, value1, value2, value3);
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_u32x4(int32_t group_id, int32_t event_id, uint32_t value1, uint32_t value2,
                                     uint32_t value3, uint32_t value4) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordU32x4(module->EventOffset + (U32)event_id, value1, value2, value3, value4);
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_u32x5(int32_t group_id, int32_t event_id, uint32_t value1, uint32_t value2,
                                     uint32_t value3, uint32_t value4, uint32_t value5) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordU32x5(module->EventOffset + (U32)event_id, value1, value2, value3, value4, value5);
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_u32x6(int32_t group_id, int32_t event_id, uint32_t value1, uint32_t value2,
                                     uint32_t value3, uint32_t value4, uint32_t value5, uint32_t value6) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordU32x6(module->EventOffset + (U32)event_id, value1, value2, value3, value4, value5, value6);
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_u32x7(int32_t group_id, int32_t event_id, uint32_t value1, uint32_t value2,
                                     uint32_t value3, uint32_t value4, uint32_t value5, uint32_t value6,
                                     uint32_t value7) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordU32x7(module->EventOffset + (U32)event_id, value1, value2, value3, value4, value5, value6,
	                           value7);
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_u32x8(int32_t group_id, int32_t event_id, uint32_t value1, uint32_t value2,
                                     uint32_t value3, uint32_t value4, uint32_t value5, uint32_t value6,
                                     uint32_t value7, uint32_t value8) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordU32x8(module->EventOffset + (U32)event_id, value1, value2, value3, value4, value5, value6,
	                           value7, value8);
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_u32x9(int32_t group_id, int32_t event_id, uint32_t value1, uint32_t value2,
                                     uint32_t value3, uint32_t value4, uint32_t value5, uint32_t value6,
                                     uint32_t value7, uint32_t value8, uint32_t value9) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordU32x9(module->EventOffset + (U32)event_id, value1, value2, value3, value4, value5, value6,
	                           value7, value8, value9);
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_u32x10(int32_t group_id, int32_t event_id, uint32_t value1, uint32_t value2,
                                      uint32_t value3, uint32_t value4, uint32_t value5, uint32_t value6,
                                      uint32_t value7, uint32_t value8, uint32_t value9, uint32_t value10) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordU32x10(module->EventOffset + (U32)event_id, value1, value2, value3, value4, value5, value6,
	                            value7, value8, value9, value10);
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_end(int32_t group_id, int32_t event_id) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordEndCall(module->EventOffset + (U32)event_id);
}

// See the header file for the function documentation
void LLTRACE_IMPL_record_event_end_u32(int32_t group_id, int32_t event_id, uint32_t value1) {
	const SEGGER_SYSVIEW_MODULE *module = (SEGGER_SYSVIEW_MODULE *)group_id;
	SEGGER_SYSVIEW_RecordEndCallU32(module->EventOffset + (U32)event_id, value1);
}

// -----------------------------------------------------------------------------
// End
// -----------------------------------------------------------------------------
