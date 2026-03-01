#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "./base64.c"
#include "../Challenge10/aes.c"

unsigned char key[16] = "YELLOW SUBMARINE";

int main(int argc, char* argv[]){

    /*unsigned char* result = convertBase64ToRawBytes("AAAA\0");
    for(int i=0;i<getRawByteLengthFromBase64String("AAAA\0");i++){
        printf("%02x",result[i]);
    }
    printf("\n");
    free(result);
//-------------------------------------------------------------------
    result = convertBase64ToRawBytes("AA++\0");
    for(int i=0;i<getRawByteLengthFromBase64String("AA++\0");i++){
        printf("%02x",result[i]);
    }
    printf("\n");
    free(result);
//-------------------------------------------------------------------
    result = convertBase64ToRawBytes("AA==\0");
    for(int i=0;i<getRawByteLengthFromBase64String("AA==\0");i++){
        printf("%02x",result[i]);
    }
    printf("\n");
    free(result);
//-------------------------------------------------------------------
    result = convertBase64ToRawBytes("AAA=\0");
    for(int i=0;i<getRawByteLengthFromBase64String("AAA=\0");i++){
        printf("%02x",result[i]);
    }
    printf("\n");
    free(result);*/


    unsigned char message[81] = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA\0";
    unsigned char postMessageBase64[185] = "Um9sbGluJyBpbiBteSA1LjAKV2l0aCBteSByYWctdG9wIGRvd24gc28gbXkgaGFpciBjYW4gYmxvdwpUaGUgZ2lybGllcyBvbiBzdGFuZGJ5IHdhdmluZyBqdXN0IHRvIHNheSBoaQpEaWQgeW91IHN0b3A/IE5vLCBJIGp1c3QgZHJvdmUgYnkK\0";

    int postMessageLength = getRawByteLengthFromBase64String(postMessageBase64);
    unsigned char* totalMessage = malloc(strlen(message)+postMessageLength);

    unsigned char* postMessage = convertBase64ToRawBytes(postMessageBase64);

    memcpy(totalMessage, message, 80);
    memcpy(totalMessage+80, postMessage,138);

    //-------------------------------------------------

    int maxMessageLength = 20;
    int previousCiphertextLength = getCiphertextLengthAES128(1+138);
    int blockSize = 0;
    for(int i=1;i<maxMessageLength;i++){
        totalMessage = calloc(i+postMessageLength, sizeof(unsigned char));
        for(int j=0;j<i;j++){
            totalMessage[j] = 'A';
        }
        memcpy(totalMessage+i,postMessage,138);

        unsigned char* ciphertext = aes_ecb_encrypt(totalMessage,i+138,key);
        int ciphertextLength = getCiphertextLengthAES128(i+138);
        if(ciphertextLength != previousCiphertextLength){
            printf("block size found!: %d\n", ciphertextLength - previousCiphertextLength);
            blockSize = ciphertextLength - previousCiphertextLength;
            break;
        }
        previousCiphertextLength = ciphertextLength;
        free(totalMessage);
    }

    // Craft a message that has the block size repeated 4 times and full of As

    int totalMessageLength = blockSize*4+138;
    totalMessage = calloc(totalMessageLength,sizeof(unsigned char));
    for(int i=0;i<blockSize*4;i++){
        totalMessage[i] = 'A';
    }
    memcpy(totalMessage+blockSize*4,postMessage,138);
    unsigned char* ciphertext = aes_ecb_encrypt(totalMessage,totalMessageLength,key);
    int ciphertextLength = getCiphertextLengthAES128(totalMessageLength);
    detectECBvsCBC(ciphertext, ciphertextLength);



    return 0;
}