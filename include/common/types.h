#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef enum {
    TYPE_INT64,
    TYPE_UINT64,
    TYPE_FLOAT64,
    TYPE_TIMESTAMP,
    TYPE_BOOL,
    TYPE_STRING
} DataType;

typedef enum {
    ENC_PLAIN,
    ENC_BITMAP,
    ENC_DICTIONARY,
    ENC_BITPACKED,
} EncodingType;

typedef enum {
    READ_DEFAULT = 0, /* AUTO (Depends on EncodingType)*/

    READ_LEARNED,
    
    READ_BTREE,
    READ_BINARY,
    READ_BITMAP
} ReadingType;

typedef enum {
    DB_OK = 0,
    DB_ERR_OOM,
    DB_ERR_IO,
    DB_ERR_INVALID_ARG,
    DB_ERR_DATA_TYPE_MISMATCH,
    DB_ERR_READING_TYPE_MISMATCH,
    DB_ERR_ENCODING_TYPE_MISMATCH,
    DB_ERR_BUFFER_TOO_SMALL,
    DB_EOF
} DbStatus;