/**
 * @file p60.c
 * @brief GomSpace NanoPower P60 system driver.
 * Astrodynamics & Control Lab. 2024. ryu@yonsei.ac.kr
 */
#include "p60.h"

#ifndef GS_PARAM_INTERNAL_USE
  #define GS_PARAM_INTERNAL_USE 1
  #include "gs/param/internal/types.h"
  #undef GS_PARAM_INTERNAL_USE
#endif
#include "gs/param/rparam.h"
#include "gs/param/table.h"

static uint8_t p60_tblmem[P60_STATIC_TABLE_BUFFER_SIZE];

#include <string.h>
void p60_debug_list_params(const char* name,
                           uint8_t type,
                           uint8_t size,
                           uint8_t count,
                           void* data,
                           FILE* stream) {
#if P60_DEBUG
    const uint8_t* byte;
    union {
        uint16_t u16; int16_t i16;
        uint32_t u32; int32_t i32;
        float flt;    double dbl;
    } tmp;

    if (!name || !data)
        return;

    fprintf(stream, "%-16.14s", name);

    byte = data;
    for (int i = 0; i < count; ++i) {
        switch (type) {
        case GS_PARAM_BOOL:
            if (i == 0)
                fprintf(stream, "BL  ");
            fprintf(stream, "%s ", *(bool*) byte ? "true" : "false");
            byte += 1;
            break;
        case GS_PARAM_INT8:
            if (i == 0)
                fprintf(stream, "I8  ");
            fprintf(stream, "%d ", *(int8_t*) byte);
            byte += 1;
            break;
        case PARAM_X8:
        case GS_PARAM_UINT8:
            if (i == 0)
                fprintf(stream, "U8  ");
            fprintf(stream, "%d ", *(uint8_t*) byte);
            byte += 1;
            break;
        case GS_PARAM_UINT16:
            if (i == 0)
                fprintf(stream, "U16 ");
            memcpy(&tmp.u16, byte, sizeof(tmp.u16));
            fprintf(stream, "%d ", tmp.u16);
            byte += sizeof(tmp.u16);
            break;
        case GS_PARAM_INT16:
            if (i == 0)
                fprintf(stream, "I16 ");
            memcpy(&tmp.i16, byte, sizeof(tmp.i16));
            fprintf(stream, "%d ", tmp.i16);
            byte += sizeof(tmp.i16);
            break;
        case PARAM_X32:
        case GS_PARAM_UINT32:
            if (i == 0)
                fprintf(stream, "U32 ");
            memcpy(&tmp.u32, byte, sizeof(tmp.u32));
            fprintf(stream, "%d ", tmp.u32);
            byte += sizeof(tmp.u32);
            break;
        case GS_PARAM_INT32:
            if (i == 0)
                fprintf(stream, "I32 ");
            memcpy(&tmp.i32, byte, sizeof(tmp.i32));
            fprintf(stream, "%d ", tmp.i32);
            byte += sizeof(tmp.i32);
            break;
        case GS_PARAM_FLOAT:
            if (i == 0)
                fprintf(stream, "FLT ");
            memcpy(&tmp.flt, byte, sizeof(tmp.flt));
            fprintf(stream, "%f ", tmp.flt);
            byte += sizeof(tmp.flt);
            break;
        case GS_PARAM_DOUBLE:
            if (i == 0)
                fprintf(stream, "DBL ");
            memcpy(&tmp.dbl, byte, sizeof(tmp.dbl));
            fprintf(stream, "%f ", tmp.dbl);
            byte += sizeof(tmp.dbl);
            break;
        case GS_PARAM_STRING:
            if (i == 0)
                fprintf(stream, "STR ");
            for (int j = 0; j < size; ++j) {
                fputc(*byte++, stream);
            }
            break;
        default:
            fprintf(stream, "unsupported data type %d\n", type);
            return;
        }
    }
#endif
    return;
}

const void* p60_get_table_rows(uint8_t node,
                               uint8_t tableId,
                               unsigned* count)
{
	switch (node) {
	case P60_DOCK_NODE:	return p60_dock_get_table_rows(tableId, count);
	case P60_PDU_NODE:	return p60_pdu_get_table_rows(tableId, count);
	case P60_ACU_NODE:	return p60_acu_get_table_rows(tableId, count);
	default: break;
	}
	return NULL;
}

int p60_table_get(uint8_t node,
                  uint8_t tableId,
                  const void* rows,
                  unsigned rowCount,
                  void* hk,
                  size_t size,
                  uint32_t timeout)
{
    int ret;
    gs_param_table_instance_t tinst;

    memset(&tinst, 0, sizeof(tinst));
    tinst.id = tableId; // ??
    tinst.memory = hk;
    tinst.memory_size = size;
    tinst.rows = rows;
    tinst.row_count = rowCount;

    ret = gs_rparam_get_full_table(&tinst,
                                   node,
                                   tableId,
                                   GS_RPARAM_MAGIC_CHECKSUM,
                                   timeout);
#if P60_DEBUG
    if (ret == GS_OK)
        gs_param_list(&tinst, true);
#endif
    return ret;
}

int p60_table_get_static(uint8_t node,
                         uint8_t tableId,
                         const void* rows,
                         unsigned rowCount,
                         size_t size,
                         uint32_t timeout)
{
    return p60_table_get(node, tableId, rows, rowCount, p60_tblmem, size, timeout);
}

int p60_table_dump_static(void* mem,
                          size_t size)
{
    if (!mem) {
        return GS_ERROR_HANDLE;
    }

    if (size > sizeof(p60_tblmem)) {
        return GS_ERROR_RANGE;
    }

    memcpy(mem, p60_tblmem, size);
    return GS_OK;
}

int p60_table_save(uint8_t node,
                   uint8_t tableId,
                   uint8_t to,
                   uint32_t timeout)
{
    return gs_rparam_save(node, timeout, tableId, to);
}

int p60_table_load(uint8_t node,
                   uint8_t tableId,
                   uint8_t from,
                   uint32_t timeout)
{
    return gs_rparam_load(node, timeout, from, tableId);
}

int p60_param_set(uint8_t node,
                  uint8_t tableId,
				  uint16_t addr,
				  uint8_t type,
				  const void* data,
				  size_t size,
                  uint32_t timeout)
{
	return gs_rparam_set(node,
						 tableId,
						 addr,
						 type,
						 GS_RPARAM_MAGIC_CHECKSUM,
						 timeout,
						 data,
						 size);
}

int p60_param_get(uint8_t node,
                  uint8_t tableId,
				  uint16_t addr,
				  uint8_t type,
				  void* data,
				  size_t size,
                  uint32_t timeout)
{
    int ret;
	ret = gs_rparam_get(node,
						tableId,
						addr,
						type,
						GS_RPARAM_MAGIC_CHECKSUM,
						timeout,
						data,
						size);
#ifdef P60_DEBUG
    if (ret == GS_OK)
        p60_debug_list_params("GETPARAM: ",
                            type,
                            size,
                            1,
                            data,
                            stdout);
#endif
    return ret;
}

int p60_param_get_array(uint8_t node,
                        uint8_t tableId,
				        uint16_t addr,
				        uint8_t type,
				        void* data,
				        size_t elementSize,
                        size_t arraySize,
                        uint32_t timeout)
{
    int ret;
    ret = gs_rparam_get_array(node,
                              tableId,
                              addr,
                              type,
                              GS_RPARAM_MAGIC_CHECKSUM,
                              timeout,
                              data,
                              elementSize,
                              arraySize);
#ifdef P60_DEBUG
    if (ret == GS_OK)
        p60_debug_list_params("GETPARAMARR: ",
                            type,
                            elementSize,
                            arraySize,
                            data,
                            stdout);
#endif
    return ret;
}
