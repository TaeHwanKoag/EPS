/**
 * @file p60.h
 * @brief GomSpace NanoPower P60 system driver.
 * Astrodynamics & Control Lab. 2024. ryu@yonsei.ac.kr
 */
#ifndef _GOMSPACE_P60_H_
#define _GOMSPACE_P60_H_

#include "p60_acu.h"
#include "p60_pdu.h"
#include "p60_dock.h"

#include "p60_device_config.h"

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#define POWER_IF_PORT   10

/**
 * @brief Retrieves the pointer to a parameter table spec.
 *
 * @param node      Target board's CSP node.
 * @param tableId   Table ID.
 * @param[out] count (optional) Returns the table item count.
 * @return          An opaque pointer to the selected gs_param_table_row_t
 *                  object (internal). NULL if arguments are invalid.
 */
const void* p60_get_table_rows(uint8_t node,
                               uint8_t tableId,
                               unsigned* count);

/**
 * @brief           Downloads a full parameter table into @a data.
 *                  Wraps gs_rparam_get_full_table().
 *
 * @param node      Target board's CSP node.
 * @param tableId   Table ID.
 * @param rows      Table spec rows (retrieved from p60_get_table_rows()).
 * @param rowCount  Table entry count.
 * @param hk        Buffer for the table data.
 * @param size      Size of @a data.
 * @param timeout   Milliseconds timeout.
 *
 * @return          gs_error_t. See gs_rparam_get_full_table().
 */
int p60_table_get(uint8_t node,
                  uint8_t tableId,
                  const void* rows,
                  unsigned rowCount,
                  void* data,
                  size_t size,
                  uint32_t timeout);

/**
 * @brief           Downloads a full parameter table into the internal static
 *                  buffer defined in p60.c. Retrieved data can be dumped using 
 *                  p60_table_dump_static().
 *
 * @param node      Target board's CSP node.
 * @param tableId   Table ID.
 * @param rows      Table spec rows (retrieved from p60_get_table_rows()).
 * @param size      Table size. Maximum P60_STATIC_TABLE_BUFFER_SIZE.
 * @param timeout   Milliseconds timeout.
 *
 * @return          gs_error_t. See gs_rparam_get_full_table().
 */
int p60_table_get_static(uint8_t node,
                         uint8_t tableId,
                         const void* rows,
                         unsigned rowCount,
                         size_t size,
                         uint32_t timeout);

/**
 * @brief           Dumps the internal static buffer on @a mem (simple memcpy).
 *
 * @param mem       Memory copied into.
 * @param size      Bytes to dump.
 *
 * @return          GS_ERROR_HANDLE if @a mem is null.
 *                  GS_ERROR_RANGE if @a size is larger than the buffer.
 *                  GS_OK otherwise.
 */
int p60_table_dump_static(void* mem, size_t size);

/**
 * @brief       Saves a table.
 *
 * @param node      Target board's CSP node.
 * @param tableId   Table ID.
 * @param to        Table ID to be dumped on.
 * @param timeout   Milliseconds timeout.
 *
 * @return          gs_error_t. See gs_rparam_save_table().
 */
int p60_table_save(uint8_t node,
                   uint8_t tableId,
                   uint8_t to,
                   uint32_t timeout);

/**
 * @brief       Loads a stored table.
 *
 * @param node      Target board's CSP node.
 * @param tableId   Table ID.
 * @param from      Table ID to load from.
 * @param timeout   Milliseconds timeout.
 *
 * @return          gs_error_t. See gs_rparam_load_table().
 */
int p60_table_load(uint8_t node,
                   uint8_t tableId,
                   uint8_t from,
                   uint32_t timeout);

/**
 * @brief       Sets the value of a single table parameter.
 *
 * @param node      Target board's CSP node.
 * @param tableId   Table ID.
 * @param addr      Parameter address.
 * @param type      Parameter type. See gs_param_type_t.
 * @param data      Data value pointer.
 * @param size      Data size.
 * @param timeout   Milliseconds timeout.
 *
 * @return          gs_error_t. See gs_rparam_get().
 */
int p60_param_set(uint8_t node,
                  uint8_t tableId,
				  uint16_t addr,
				  uint8_t type,
				  const void* data,
				  size_t size,
                  uint32_t timeout);

/**
 * @brief       Retrieves a single table parameter.
 *
 * @param node      Target board's CSP node.
 * @param tableId   Table ID.
 * @param addr      Parameter address.
 * @param type      Parameter type. See gs_param_type_t.
 * @param[out] data Data buffer.
 * @param size      Data size.
 * @param timeout   Milliseconds timeout.
 *
 * @return          gs_error_t. See gs_rparam_get().
 */
int p60_param_get(uint8_t node,
                  uint8_t tableId,
				  uint16_t addr,
				  uint8_t type,
				  void* data,
				  size_t size,
                  uint32_t timeout);

/**
 * @brief       Retrieves a table parameter array.
 *
 * @param node      Target board's CSP node.
 * @param tableId   Table ID.
 * @param addr      Parameter address.
 * @param type      Parameter type. See gs_param_type_t.
 * @param[out] data Data buffer.
 * @param elementSize Data item size.
 * @param arraySize Number of items.
 * @param timeout   Milliseconds timeout.
 *
 * @return          gs_error_t. See gs_rparam_get_array().
 */
int p60_param_get_array(uint8_t node,
                        uint8_t tableId,
				        uint16_t addr,
				        uint8_t type,
				        void* data,
				        size_t elementSize,
                        size_t arraySize,
                        uint32_t timeout);

void p60_debug_list_params(const char* name,
                           uint8_t type,
                           uint8_t size,
                           uint8_t count,
                           void* data,
                           FILE* stream);

#endif