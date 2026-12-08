#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (strstr(argv[2], ".bmp") == NULL)
        return e_failure;

    decInfo->stego_image_fname = argv[2];

    if (argv[3] != NULL)
        decInfo->output_fname = argv[3];
    else
        decInfo->output_fname = "decoded.txt";

    return e_success;
}

Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    if (decInfo->fptr_stego_image == NULL)
        return e_failure;

    decInfo->fptr_output = fopen(decInfo->output_fname, "w");
    if (decInfo->fptr_output == NULL)
        return e_failure;

    return e_success;
}

char decode_byte_from_lsb(char *buffer)
{
    char ch = 0;

    for (int i = 0; i < 8; i++)
    {
        ch |= ((buffer[i] & 1) << i);
    }

    return ch;
}

int decode_size_from_lsb(FILE *fptr_stego_image)
{
    char buffer[32];
    int size = 0;

    fread(buffer, 32, 1, fptr_stego_image);

    for (int i = 0; i < 32; i++)
    {
        size |= ((buffer[i] & 1) << i);
    }

    return size;
}

Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image)
{
    char buffer[8];

    for (int i = 0; i < size; i++)
    {
        fread(buffer, 8, 1, fptr_stego_image);
        data[i] = decode_byte_from_lsb(buffer);
    }

    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic[3];
    decode_data_from_image(magic, 2, decInfo->fptr_stego_image);
    magic[2] = '\0';

    if (strcmp(magic, MAGIC_STRING) == 0)
        return e_success;

    return e_failure;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    decInfo->extn_size = decode_size_from_lsb(decInfo->fptr_stego_image);
    return e_success;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    decode_data_from_image(decInfo->extn_secret_file,
                           decInfo->extn_size,
                           decInfo->fptr_stego_image);

    decInfo->extn_secret_file[decInfo->extn_size] = '\0';
    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    decInfo->secret_file_size =
        decode_size_from_lsb(decInfo->fptr_stego_image);

    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];

    for (int i = 0; i < decInfo->secret_file_size; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        fputc(decode_byte_from_lsb(buffer), decInfo->fptr_output);
    }

    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    if (open_decode_files(decInfo) == e_failure)
        return e_failure;

    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    if (decode_magic_string(decInfo) == e_failure)
        return e_failure;

    decode_secret_file_extn_size(decInfo);
    decode_secret_file_extn(decInfo);
    decode_secret_file_size(decInfo);
    decode_secret_file_data(decInfo);

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);

    return e_success;
}
