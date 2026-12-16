#include "embedded_string.h"

#include <string.h>

static emb_string_status find_terminator(
    const char *text,
    size_t readable_size,
    size_t *length)
{
    size_t offset = 0U;

    for (offset = 0U; offset < readable_size; ++offset)
    {
        if (text[offset] == '\0')
        {
            *length = offset;
            return EMB_STRING_OK;
        }
    }

    return EMB_STRING_NOT_TERMINATED;
}

emb_string_status emb_string_length(
    const char *text,
    size_t readable_size,
    size_t *length)
{
    if (text == NULL || length == NULL)
    {
        return EMB_STRING_INVALID_ARGUMENT;
    }

    return find_terminator(text, readable_size, length);
}

emb_string_status emb_string_compare(
    const char *left,
    size_t left_readable_size,
    const char *right,
    size_t right_readable_size,
    int *comparison)
{
    size_t left_length = 0U;
    size_t right_length = 0U;
    size_t offset = 0U;
    emb_string_status status = EMB_STRING_INVALID_ARGUMENT;

    if (left == NULL || right == NULL || comparison == NULL)
    {
        return EMB_STRING_INVALID_ARGUMENT;
    }

    status = find_terminator(left, left_readable_size, &left_length);
    if (status != EMB_STRING_OK)
    {
        return status;
    }

    status = find_terminator(right, right_readable_size, &right_length);
    if (status != EMB_STRING_OK)
    {
        return status;
    }

    for (offset = 0U; offset < left_length && offset < right_length; ++offset)
    {
        unsigned char left_byte = (unsigned char)left[offset];
        unsigned char right_byte = (unsigned char)right[offset];

        if (left_byte != right_byte)
        {
            *comparison = left_byte < right_byte ? -1 : 1;
            return EMB_STRING_OK;
        }
    }

    if (left_length == right_length)
    {
        *comparison = 0;
    }
    else
    {
        *comparison = left_length < right_length ? -1 : 1;
    }

    return EMB_STRING_OK;
}

emb_string_status emb_string_copy(
    char *destination,
    size_t destination_capacity,
    const char *source,
    size_t source_readable_size)
{
    size_t source_length = 0U;
    emb_string_status status = EMB_STRING_INVALID_ARGUMENT;

    if (destination == NULL || source == NULL)
    {
        return EMB_STRING_INVALID_ARGUMENT;
    }

    status = find_terminator(source, source_readable_size, &source_length);
    if (status != EMB_STRING_OK)
    {
        return status;
    }

    if (destination_capacity <= source_length)
    {
        return EMB_STRING_INSUFFICIENT_CAPACITY;
    }

    memmove(destination, source, source_length + 1U);
    return EMB_STRING_OK;
}

emb_string_status emb_string_append(
    char *destination,
    size_t destination_capacity,
    const char *source,
    size_t source_readable_size)
{
    size_t destination_length = 0U;
    size_t source_length = 0U;
    emb_string_status status = EMB_STRING_INVALID_ARGUMENT;

    if (destination == NULL || source == NULL)
    {
        return EMB_STRING_INVALID_ARGUMENT;
    }

    status = find_terminator(destination, destination_capacity, &destination_length);
    if (status != EMB_STRING_OK)
    {
        return status;
    }

    status = find_terminator(source, source_readable_size, &source_length);
    if (status != EMB_STRING_OK)
    {
        return status;
    }

    if (source_length >= destination_capacity - destination_length)
    {
        return EMB_STRING_INSUFFICIENT_CAPACITY;
    }

    memmove(
        destination + destination_length,
        source,
        source_length + 1U);
    return EMB_STRING_OK;
}

emb_string_status emb_string_find(
    const char *haystack,
    size_t haystack_length,
    const char *needle,
    size_t needle_length,
    size_t *match_offset)
{
    size_t offset = 0U;

    if (haystack == NULL || needle == NULL || match_offset == NULL)
    {
        return EMB_STRING_INVALID_ARGUMENT;
    }

    if (needle_length > haystack_length)
    {
        return EMB_STRING_NOT_FOUND;
    }

    if (needle_length == 0U)
    {
        *match_offset = 0U;
        return EMB_STRING_OK;
    }

    for (offset = 0U; offset <= haystack_length - needle_length; ++offset)
    {
        if (memcmp(haystack + offset, needle, needle_length) == 0)
        {
            *match_offset = offset;
            return EMB_STRING_OK;
        }
    }

    return EMB_STRING_NOT_FOUND;
}

emb_string_status emb_string_find_char(
    const char *text,
    size_t text_length,
    char needle,
    size_t *match_offset)
{
    size_t offset = 0U;

    if (text == NULL || match_offset == NULL)
    {
        return EMB_STRING_INVALID_ARGUMENT;
    }

    for (offset = 0U; offset < text_length; ++offset)
    {
        if (text[offset] == needle)
        {
            *match_offset = offset;
            return EMB_STRING_OK;
        }
    }

    return EMB_STRING_NOT_FOUND;
}

emb_string_status emb_string_starts_with(
    const char *text,
    size_t text_length,
    const char *prefix,
    size_t prefix_length)
{
    if (text == NULL || prefix == NULL)
    {
        return EMB_STRING_INVALID_ARGUMENT;
    }

    if (prefix_length > text_length)
    {
        return EMB_STRING_NOT_FOUND;
    }

    if (prefix_length == 0U)
    {
        return EMB_STRING_OK;
    }

    if (memcmp(text, prefix, prefix_length) == 0)
    {
        return EMB_STRING_OK;
    }

    return EMB_STRING_NOT_FOUND;
}

emb_string_status emb_string_ends_with(
    const char *text,
    size_t text_length,
    const char *suffix,
    size_t suffix_length)
{
    if (text == NULL || suffix == NULL)
    {
        return EMB_STRING_INVALID_ARGUMENT;
    }

    if (suffix_length > text_length)
    {
        return EMB_STRING_NOT_FOUND;
    }

    if (suffix_length == 0U)
    {
        return EMB_STRING_OK;
    }

    if (memcmp(text + text_length - suffix_length,
               suffix,
               suffix_length) == 0)
    {
        return EMB_STRING_OK;
    }

    return EMB_STRING_NOT_FOUND;
}
