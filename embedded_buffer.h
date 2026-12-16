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

typedef struct
{
    unsigned char *data;
    size_t length;
    size_t capacity;
} emb_buffer;

/*
 * These functions operate on byte ranges, not C strings. Lengths count all
 * bytes, including any embedded NUL bytes. Input pointers may be NULL only
 * for zero-length inputs. A destination may be NULL only when no bytes are
 * written.
 */

/*
 * Call-site rules for emb_buffer objects:
 * - Initialize an object before any other object API call.
 * - storage_capacity must be the actual writable size of storage, and the
 *   storage must remain valid for the object's lifetime.
 * - Prefer object APIs for buffers with a persistent length and capacity;
 *   use the raw pointer APIs for independent byte ranges.
 * - Keep length <= capacity. Treat the object's fields as library-managed;
 *   do not change them directly or shallow-copy an object for independent use.
 * - Every source length must describe bytes that are actually readable.
 * - Check each returned status before relying on the operation's result.
 *
 * The API maintains length and capacity relationships, but C cannot verify
 * that a caller-provided pointer or capacity matches the actual allocation.
 * Embedded NUL bytes are data; these objects are not NUL-terminated strings.
 */
emb_buffer_status emb_buffer_init(
    emb_buffer *buffer,
    unsigned char *storage,
    size_t storage_capacity,
    size_t initial_length);

/*
 * Replace the contents or append bytes, updating length only on success.
 * Both operations support source/destination overlap. A failed operation
 * leaves the object contents and length unchanged.
 */
emb_buffer_status emb_buffer_assign(
    emb_buffer *buffer,
    const unsigned char *source,
    size_t source_length);

emb_buffer_status emb_buffer_append_bytes(
    emb_buffer *buffer,
    const unsigned char *source,
    size_t source_length);

/* Find data within the object's current contents, not its unused capacity. */
emb_buffer_status emb_buffer_find_in(
    const emb_buffer *buffer,
    const unsigned char *needle,
    size_t needle_length,
    size_t *match_offset);

emb_buffer_status emb_buffer_find_byte_in(
    const emb_buffer *buffer,
    unsigned char byte,
    size_t *match_offset);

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
 * overlap and leaves destination and new_length unchanged on failure.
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
