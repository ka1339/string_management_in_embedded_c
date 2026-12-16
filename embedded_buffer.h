#ifndef EMBEDDED_BUFFER_H
#define EMBEDDED_BUFFER_H

#include <stddef.h>

typedef enum
{
    EMB_BUFFER_INVALID_ARGUMENT = -1,
    EMB_BUFFER_NOT_FOUND = 0,
    EMB_BUFFER_OK = 1,
    EMB_BUFFER_INSUFFICIENT_CAPACITY = 2
} emb_buffer_status;

/*
 * These functions operate on byte ranges, not C strings. Lengths count all
 * bytes, including any embedded NUL bytes. Input pointers may be NULL only
 * for zero-length inputs. A destination may be NULL only when no bytes are
 * written.
 */

/*
 * Copy source_length bytes into destination. The operation supports overlap
 * and leaves destination unchanged when capacity is insufficient.
 */
emb_buffer_status emb_buffer_copy(
    unsigned char *destination,
    size_t destination_capacity,
    const unsigned char *source,
    size_t source_length);

/*
 * Append source_length bytes after destination_length bytes already in
 * destination. Writes new_length only on success. The operation supports
 * overlap and leaves both outputs unchanged on failure.
 */
emb_buffer_status emb_buffer_append(
    unsigned char *destination,
    size_t destination_length,
    size_t destination_capacity,
    const unsigned char *source,
    size_t source_length,
    size_t *new_length);

/*
 * Compare two byte ranges lexicographically. Writes -1, 0, or 1 to
 * comparison only on success.
 */
emb_buffer_status emb_buffer_compare(
    const unsigned char *left,
    size_t left_length,
    const unsigned char *right,
    size_t right_length,
    int *comparison);

/*
 * Find the first occurrence of needle in haystack. An empty needle matches
 * at offset zero. Writes match_offset only on success.
 */
emb_buffer_status emb_buffer_find(
    const unsigned char *haystack,
    size_t haystack_length,
    const unsigned char *needle,
    size_t needle_length,
    size_t *match_offset);

/* Find the first occurrence of byte. Writes match_offset only on success. */
emb_buffer_status emb_buffer_find_byte(
    const unsigned char *buffer,
    size_t buffer_length,
    unsigned char byte,
    size_t *match_offset);

#endif
