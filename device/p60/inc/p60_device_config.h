#ifndef _P60_DEVICE_CONFIG_H_
#define _P60_DEVICE_CONFIG_H_

/**
 * @brief If 1, displays retreived parameters to stdout.
 */
#define P60_DEBUG                       0

/**
 * @brief P60 Dock (motherboard) CSP address.
 */
#define P60_DOCK_NODE                   01

/**
 * @brief P60 ACU CSP address.
 */
#define P60_ACU_NODE                    12

/**
 * @brief P60 PDU CSP address.
 */
#define P60_PDU_NODE                    23

/**
 * @brief GomSpace CSP rparam packet port.
 */
#define P60_PORT_RPARAM                 7

/**
 * @brief GomSpace CSP ground watchdog clear packet port.
 */
#define P60_PORT_GNDWDT_RESET           9

/**
 * @brief Size of the internal static table buffer. See p60_table_get_static().
 */
#define P60_STATIC_TABLE_BUFFER_SIZE    512

#endif