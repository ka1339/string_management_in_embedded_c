#include "embedded_buffer.h"

#include <string.h>

static int buffer_is_valid(const emb_buffer *buffer)
{
    return buffer != NULL &&
           buffer->length <= buffer->capacity &&
           (buffer->data != NULL || buffer->capacity == 0U);
}

emb_buffer_status emb_buffer_init(
    emb_buffer *buffer,
    unsigned char *storage,
    size_t storage_capacity,
    size_t initial_length)
{
    if (buffer == NULL ||
        initial_length > storage_capacity ||
        (storage == NULL && storage_capacity != 0U))
    {
        return EMB_BUFFER_INVALID_ARGUMENT;
    }

    buffer->data = storage;
    buffer->length = initial_length;
    buffer->capacity = storage_capacity;
    return EMB_BUFFER_OK;
}

emb_buffer_status emb_buffer_assign(
    emb_buffer *buffer,
    const unsigned char *source,
    size_t source_length)
{
    emb_buffer_status status = EMB_BUFFER_INVALID_ARGUMENT;

    if (!buffer_is_valid(buffer))
    {
        return EMB_BUFFER_INVALID_ARGUMENT;
    }

    status = emb_buffer_copy(
        buffer->data, buffer->capacity, source, source_length);
    if (status == EMB_BUFFER_OK)
    {
        buffer->length = source_length;
    }

    return status;
}

emb_buffer_status emb_buffer_append_bytes(
    emb_buffer *buffer,
    const unsigned char *source,
    size_t source_length)
{
    size_t new_length = 0U;
    emb_buffer_status status = EMB_BUFFER_INVALID_ARGUMENT;

    if (!buffer_is_valid(buffer))
    {
        return EMB_BUFFER_INVALID_ARGUMENT;
    }

    status = emb_buffer_append(
        buffer->data,
        buffer->length,
        buffer->capacity,
        source,
        source_length,
        &new_length);
    if (status == EMB_BUFFER_OK)
    {
        buffer->length = new_length;
    }

    return status;
}

emb_buffer_status emb_buffer_find_in(
    const emb_buffer *buffer,
    const unsigned char *needle,
    size_t needle_length,
    size_t *match_offset)
{
    if (!buffer_is_valid(buffer))
    {
        return EMB_BUFFER_INVALID_ARGUMENT;
    }

    return emb_buffer_find(
        buffer->data,
        buffer->length,
        needle,
        needle_length,
        match_offset);
}

emb_buffer_status emb_buffer_find_byte_in(
    const emb_buffer *buffer,
    unsigned char byte,
    size_t *match_offset)
{
    if (!buffer_is_valid(buffer))
    {
        return EMB_BUFFER_INVALID_ARGUMENT;
    }

    return emb_buffer_find_byte(
        buffer->data,
        buffer->length,
        byte,
        match_offset);
}

emb_buffer_status emb_buffer_copy(
    unsigned char *destination,
    size_t destination_capacity,
    const unsigned char *source,
    size_t source_length)
{
    if ((destination == NULL && source_length != 0U) ||
        (source == NULL && source_length != 0U))
    {
        return EMB_BUFFER_INVALID_ARGUMENT;
    }

    if (source_length > destination_capacity)
    {
        return EMB_BUFFER_INSUFFICIENT_CAPACITY;
    }

    if (source_length != 0U)
    {
        memmove(destination, source, source_length);
    }

    return EMB_BUFFER_OK;
}

emb_buffer_status emb_buffer_append(
    unsigned char *destination,
    size_t destination_length,
    size_t destination_capacity,
    const unsigned char *source,
    size_t source_length,
    size_t *new_length)
{
    if (new_length == NULL ||
        (destination == NULL &&
         (destination_length != 0U || source_length != 0U)) ||
        (source == NULL && source_length != 0U) ||
        destination_length > destination_capacity)
    {
        return EMB_BUFFER_INVALID_ARGUMENT;
    }

    if (source_length > destination_capacity - destination_length)
    {
        return EMB_BUFFER_INSUFFICIENT_CAPACITY;
    }

    if (source_length != 0U)
    {
        memmove(destination + destination_length, source, source_length);
    }

    *new_length = destination_length + source_length;
    return EMB_BUFFER_OK;
}

emb_buffer_status emb_buffer_compare(
    const unsigned char *left,
    size_t left_length,
    const unsigned char *right,
    size_t right_length,
    int *comparison)
{
    size_t common_length = 0U;
    int result = 0;

    if (comparison == NULL ||
        (left == NULL && left_length != 0U) ||
        (right == NULL && right_length != 0U))
    {
        return EMB_BUFFER_INVALID_ARGUMENT;
    }

    common_length = left_length < right_length ? left_length : right_length;
    if (common_length != 0U)
    {
        result = memcmp(left, right, common_length);
    }

    if (result < 0)
    {
        *comparison = -1;
    }
    else if (result > 0)
    {
        *comparison = 1;
    }
    else if (left_length == right_length)
    {
        *comparison = 0;
    }
    else
    {
        *comparison = left_length < right_length ? -1 : 1;
    }

    return EMB_BUFFER_OK;
}

emb_buffer_status emb_buffer_find(
    const unsigned char *haystack,
    size_t haystack_length,
    const unsigned char *needle,
    size_t needle_length,
    size_t *match_offset)
{
    size_t offset = 0U;

    if (match_offset == NULL ||
        (haystack == NULL && haystack_length != 0U) ||
        (needle == NULL && needle_length != 0U))
    {
        return EMB_BUFFER_INVALID_ARGUMENT;
    }

    if (needle_length > haystack_length)
    {
        return EMB_BUFFER_NOT_FOUND;
    }

    if (needle_length == 0U)
    {
        *match_offset = 0U;
        return EMB_BUFFER_OK;
    }

    for (offset = 0U; offset <= haystack_length - needle_length; ++offset)
    {
        if (memcmp(haystack + offset, needle, needle_length) == 0)
        {
            *match_offset = offset;
            return EMB_BUFFER_OK;
        }
    }

    return EMB_BUFFER_NOT_FOUND;
}

emb_buffer_status emb_buffer_find_byte(
    const unsigned char *buffer,
    size_t buffer_length,
    unsigned char byte,
    size_t *match_offset)
{
    size_t offset = 0U;

    if (match_offset == NULL || (buffer == NULL && buffer_length != 0U))
    {
        return EMB_BUFFER_INVALID_ARGUMENT;
    }

    for (offset = 0U; offset < buffer_length; ++offset)
    {
        if (buffer[offset] == byte)
        {
            *match_offset = offset;
            return EMB_BUFFER_OK;
        }
    }

    return EMB_BUFFER_NOT_FOUND;
}
