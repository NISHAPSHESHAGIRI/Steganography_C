#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "decode.h"

int main(int argc, char **argv)
{
    if(argc >= 3)
    {
        if(check_operation_type(argv) == e_encode)
        {
            printf("Selected encoding\n");

            EncodeInfo encode;

            if(read_and_validate_encode_args(argv, &encode) == e_success)
            {
                printf("read_and_validate_encode_args is a sucess\n");

                if(do_encoding(&encode) == e_success)
                {
                    printf("Encoding is a success\n");
                }
                else
                {
                    printf("Encoding is a failure\n");
                }
            }
            else
            {
                printf("read_and_validate_encode_args is a failure\n");
            }
        }
        else if(check_operation_type(argv) == e_decode)
        {
            printf("Selected decoding\n");

            DecodeInfo decInfo;

            if(read_and_validate_decode_args(argv, &decInfo) == e_success)
            {
                if(do_decoding(&decInfo) == e_success)
                {
                    printf("Decoding Successful\n");
                }
                else
                {
                    printf("Decoding Failed\n");
                }
            }
            else
            {
                printf("Invalid decode arguments\n");
            }
        }
    }

    return 0;
}

/* Check operation type */

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}