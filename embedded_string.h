#ifndef EMBEDDED_STRING_H
#define EMBEDDED_STRING_H

#include <stddef.h>
#include <stdint.h>

/*
 * Embedded C string-handling guidance
 *
 * +----------------------+-----------------------------------------------+
 * | Use                  | Function / rule                              |
 * +----------------------+-----------------------------------------------+
 * | Recommended          | snprintf(dst, sizeof dst, ...); check errors |
 * |                      | and truncation (result >= sizeof dst).       |
 * | Recommended          | fgets(dst, sizeof dst, stream); handle a     |
 * |                      | possibly truncated line.                     |
 * | Recommended          | emb_string_find(...); pass readable byte     |
 * |                      | lengths; no NUL terminator is required.      |
 * | Recommended          | emb_string_length (bounded strlen) and      |
 * |                      | emb_string_compare (bounded strcmp).        |
 * | Recommended          | emb_string_copy/append (bounded strcpy/strcat|
 * |                      | alternatives); pass actual buffer sizes.    |
 * | Conditional          | memcpy/memmove: validate source bytes and    |
 * |                      | destination capacity; these are byte APIs.  |
 * | Conditional          | strncmp: both compared regions must be       |
 * |                      | readable; it does not protect destinations. |
 * +----------------------+-----------------------------------------------+
 * | Avoid                | gets (removed in C11), strcpy, strcat,       |
 * |                      | sprintf, vsprintf: no destination capacity.  |
 * | Avoid on unbounded   | strlen, strcmp, strstr: can read past the   |
 * | or untrusted strings | readable region without a valid terminator. |
 * |                      | Use emb_string_length/compare/find instead. |
 * | Avoid                | scanf("%s") without a field width: no       |
 * |                      | destination capacity is enforced.           |
 * | Not a safe substitute | strncpy/strncat: may leave strings         |
 * |                      | unterminated; size semantics are error-prone.|
 * +----------------------+-----------------------------------------------+
 *
 * snprintf/fgets are not automatically safe: pass the actual capacity and
 * handle truncation/errors. strnlen is not an ISO C function; use
 * emb_string_length for portable bounded length checks. C11 Annex K *_s
 * functions are optional and are not portable assumptions. A supplied
 * length must describe bytes that are actually readable; do not confuse
 * destination capacity with input length.
 *
 * For any explicit length passed to this library, that many bytes must
 * actually be readable. A destination capacity is not interchangeable with
 * the current readable string length.
 */

typedef enum
{
    EMB_STRING_INVALID_ARGUMENT = -1,
    EMB_STRING_NOT_FOUND = 0,
    EMB_STRING_OK = 1,
    EMB_STRING_NOT_TERMINATED = 2,
    EMB_STRING_INSUFFICIENT_CAPACITY = 3
} emb_string_status;

/*
 * Find the NUL terminator within readable_size bytes. Writes length only on
 * success; readable_size includes the terminator when one is present.
 */
emb_string_status emb_string_length(
    const char *text,
    size_t readable_size,
    size_t *length);

/*
 * Bounded strcmp equivalent. Each readable size must include a NUL
 * terminator. On success, writes a negative, zero, or positive comparison.
 */
emb_string_status emb_string_compare(
    const char *left,
    size_t left_readable_size,
    const char *right,
    size_t right_readable_size,
    int8_t *comparison);

/*
 * Bounded strcpy/strcat alternatives. Source and, for append, destination
 * must be NUL-terminated within their supplied readable capacities.
 * Destination capacity includes space for the final NUL. On failure, the
 * destination is left unchanged. Overlapping source and destination are
 * supported.
 */
emb_string_status emb_string_copy(
    char *destination,
    size_t destination_capacity,
    const char *source,
    size_t source_readable_size);

emb_string_status emb_string_append(
    char *destination,
    size_t destination_capacity,
    const char *source,
    size_t source_readable_size);

/*
 * Search a bounded byte range for another bounded byte range.
 * Neither input needs a NUL terminator. On FOUND, writes the first matching
 * byte offset; on other results, leaves match_offset unchanged.
 * An empty needle matches at offset 0. All pointers, including match_offset,
 * must be non-NULL, and each input length must describe readable storage.
 */
emb_string_status emb_string_find(
    const char *haystack,
    size_t haystack_length,
    const char *needle,
    size_t needle_length,
    size_t *match_offset);

/*
 * Search a bounded byte range for one byte.
 * On success, writes the first matching byte offset.
 */
emb_string_status emb_string_find_char(
    const char *text,
    size_t text_length,
    char needle,
    size_t *match_offset);

/*
 * Check a bounded prefix or suffix without requiring NUL terminators.
 * An empty prefix/suffix matches successfully.
 */
emb_string_status emb_string_starts_with(
    const char *text,
    size_t text_length,
    const char *prefix,
    size_t prefix_length);

emb_string_status emb_string_ends_with(
    const char *text,
    size_t text_length,
    const char *suffix,
    size_t suffix_length);

#endif
