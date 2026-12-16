#include "embedded_buffer.h"
#include "embedded_string.h"

#include <stdio.h>
#include <string.h>

static const char *status_name(emb_string_status status)
{
    switch (status)
    {
    case EMB_STRING_INVALID_ARGUMENT:
        return "INVALID_ARGUMENT";
    case EMB_STRING_NOT_FOUND:
        return "NOT_FOUND";
    case EMB_STRING_OK:
        return "OK";
    case EMB_STRING_NOT_TERMINATED:
        return "NOT_TERMINATED";
    case EMB_STRING_INSUFFICIENT_CAPACITY:
        return "INSUFFICIENT_CAPACITY";
    default:
        return "UNKNOWN";
    }
}

static const char *buffer_status_name(emb_buffer_status status)
{
    switch (status)
    {
    case EMB_BUFFER_INVALID_ARGUMENT:
        return "INVALID_ARGUMENT";
    case EMB_BUFFER_NOT_FOUND:
        return "NOT_FOUND";
    case EMB_BUFFER_OK:
        return "OK";
    case EMB_BUFFER_INSUFFICIENT_CAPACITY:
        return "INSUFFICIENT_CAPACITY";
    default:
        return "UNKNOWN";
    }
}

int main(void)
{
    const char text[] = "embedded";
    const char equal_text[] = {'e', 'm', 'b', 'e', 'd', 'd', 'e', 'd', '\0'};
    char destination[32] = "Hello";
    const char suffix[] = " world";
    const char message[] = "bounded string search";
    const char term[] = "string";
    emb_string_status status = EMB_STRING_INVALID_ARGUMENT;
    size_t length = 0U;
    int comparison = 0;
    size_t offset = 0U;

    status = emb_string_length(text, sizeof text, &length);
    printf("emb_string_length: %s, length=%zu\n",
           status_name(status), length);
    if (status != EMB_STRING_OK)
    {
        return 1;
    }

    status = emb_string_compare(
        text, sizeof text,
        equal_text, sizeof equal_text,
        &comparison);
    printf("emb_string_compare: %s, comparison=%d\n",
           status_name(status), comparison);
    if (status != EMB_STRING_OK)
    {
        return 1;
    }

    status = emb_string_copy(
        destination, sizeof destination,
        text, sizeof text);
    printf("emb_string_copy: %s, destination=\"%s\"\n",
           status_name(status), destination);
    if (status != EMB_STRING_OK)
    {
        return 1;
    }

    status = emb_string_append(
        destination, sizeof destination,
        suffix, sizeof suffix);
    printf("emb_string_append: %s, destination=\"%s\"\n",
           status_name(status), destination);
    if (status != EMB_STRING_OK)
    {
        return 1;
    }

    status = emb_string_find(
        message, sizeof message - 1U,
        term, sizeof term - 1U,
        &offset);
    printf("emb_string_find: %s, offset=%zu\n",
           status_name(status), offset);
    if (status != EMB_STRING_OK)
    {
        return 1;
    }

    status = emb_string_find_char(
        message, sizeof message - 1U,
        's',
        &offset);
    printf("emb_string_find_char: %s, offset=%zu\n",
           status_name(status), offset);
    if (status != EMB_STRING_OK)
    {
        return 1;
    }

    status = emb_string_starts_with(
        text, sizeof text - 1U,
        "embed", 5U);
    printf("emb_string_starts_with: %s\n",
           status_name(status));
    if (status != EMB_STRING_OK)
    {
        return 1;
    }

    status = emb_string_ends_with(
        text, sizeof text - 1U,
        "ded", 3U);
    printf("emb_string_ends_with: %s\n",
           status_name(status));
    if (status != EMB_STRING_OK)
    {
        return 1;
    }

    printf("\nBinary buffer API example:\n");

    const unsigned char packet[] = {0x48U, 0x00U, 0x49U};
    const unsigned char suffix_bytes[] = {0x00U, 0x21U};
    unsigned char packet_storage[8] = {0U};
    emb_buffer packet_buffer;
    emb_buffer_status buffer_status = emb_buffer_init(
        &packet_buffer, packet_storage, sizeof packet_storage, 0U);
    if (buffer_status != EMB_BUFFER_OK)
    {
        fprintf(stderr, "emb_buffer_init: %s\n",
                buffer_status_name(buffer_status));
        return 1;
    }

    buffer_status = emb_buffer_assign(
        &packet_buffer, packet, sizeof packet);
    if (buffer_status != EMB_BUFFER_OK)
    {
        fprintf(stderr, "emb_buffer_assign: %s\n",
                buffer_status_name(buffer_status));
        return 1;
    }

    buffer_status = emb_buffer_append_bytes(
        &packet_buffer, suffix_bytes, sizeof suffix_bytes);
    if (buffer_status != EMB_BUFFER_OK)
    {
        fprintf(stderr, "emb_buffer_append_bytes: %s\n",
                buffer_status_name(buffer_status));
        return 1;
    }

    buffer_status = emb_buffer_find_byte_in(
        &packet_buffer, 0x00U, &offset);
    if (buffer_status != EMB_BUFFER_OK)
    {
        fprintf(stderr, "emb_buffer_find_byte_in: %s\n",
                buffer_status_name(buffer_status));
        return 1;
    }

    printf("length=%zu, first NUL byte offset=%zu, bytes=",
           packet_buffer.length, offset);
    for (size_t byte_index = 0U;
         byte_index < packet_buffer.length;
         ++byte_index)
    {
        printf("%s%02X",
               byte_index == 0U ? "" : " ",
               (unsigned int)packet_buffer.data[byte_index]);
    }
    printf("\n");

    printf("\nStandard C function examples:\n");

    char formatted[32] = {0};
    int formatted_length = snprintf(
        formatted, sizeof formatted,
        "device=%s count=%d",
        "sensor", 3);
    if (formatted_length < 0 ||
        (size_t)formatted_length >= sizeof formatted)
    {
        printf("snprintf: error or truncation\n");
        return 1;
    }
    printf("snprintf: formatted=\"%s\"\n", formatted);

    char line[32] = {0};
    FILE *stream = tmpfile();
    if (stream == NULL)
    {
        printf("fgets: temp stream creation failed\n");
        return 1;
    }
    fputs("safe line\n", stream);
    rewind(stream);
    if (fgets(line, sizeof line, stream) == NULL)
    {
        printf("fgets: read failed\n");
        fclose(stream);
        return 1;
    }
    fclose(stream);
    line[strcspn(line, "\r\n")] = '\0';
    printf("fgets: line=\"%s\"\n", line);

    char copied[16] = {0};
    memcpy(copied, "ABC", sizeof "ABC");
    printf("memcpy: copied=\"%s\"\n", copied);

    char moved[] = "ABCDE";
    memmove(moved + 1, moved, 3U);
    moved[4] = '\0';
    printf("memmove: moved=\"%s\"\n", moved);

    int compare_result = strncmp("alpha", "alpine", 5U);
    printf("strncmp: comparison=%d\n", compare_result);

    return 0;
}
