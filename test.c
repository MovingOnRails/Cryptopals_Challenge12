#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "./base64.c"
#include "../Challenge10/aes.c"

bool blocksEqual(unsigned char* a, unsigned char* b){
    int BLOCK_SIZE = 16;
    return memcmp(a, b, BLOCK_SIZE) == 0;
}

unsigned char key[16] = "YELLOW SUBMARINE";

unsigned char* oracle(unsigned char* message, int messageLength, int* ciphertextLength){

    unsigned char postMessageBase64[185] = "Um9sbGluJyBpbiBteSA1LjAKV2l0aCBteSByYWctdG9wIGRvd24gc28gbXkgaGFpciBjYW4gYmxvdwpUaGUgZ2lybGllcyBvbiBzdGFuZGJ5IHdhdmluZyBqdXN0IHRvIHNheSBoaQpEaWQgeW91IHN0b3A/IE5vLCBJIGp1c3QgZHJvdmUgYnkK\0";

    int postMessageLength = getRawByteLengthFromBase64String(postMessageBase64);
    unsigned char* totalMessage = malloc(messageLength+postMessageLength);

    unsigned char* postMessage = convertBase64ToRawBytes(postMessageBase64);

    memcpy(totalMessage, message, messageLength);
    memcpy(totalMessage+messageLength, postMessage,postMessageLength);

    unsigned char* result = aes_ecb_encrypt(totalMessage, messageLength+postMessageLength,key);

    *ciphertextLength = getCiphertextLengthAES128(messageLength + postMessageLength);

    return result;
}

bool blockEquals(unsigned char* a, unsigned char* b){
    int blockSize = 16;
    return memcmp(a,b,blockSize) == 0;
}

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

    // TODO make a dictionary with every char the same and the last character changed to match the 256 ascii values.
    // After doing that craft a message with one less byte to complete the block
    // Match the first byte of the postMessage to the key the dictionary has

    int BLOCK_SIZE = 16;

    int totalLength = 0;
    int recoveredLength = 0;

    unsigned char* tmp = oracle((unsigned char*)"\0",0,&totalLength);
    free(tmp);
    
    unsigned char* recovered = malloc(totalLength);
    int recoveredCount = 0;

    while(recoveredCount<totalLength){
        size_t prefixLength = BLOCK_SIZE - (recoveredCount%BLOCK_SIZE) -1;
        size_t blockIndex = recoveredCount/BLOCK_SIZE;

        unsigned char byteFound = 0;
        bool match = false;

        unsigned char* dictInput = calloc(BLOCK_SIZE,1);

        int paddingStart = (recoveredCount < BLOCK_SIZE) ? BLOCK_SIZE -1- recoveredCount : 0;
        memset(dictInput,'A',paddingStart);

        int knownsToCopy = (recoveredCount < BLOCK_SIZE) ? recoveredCount : BLOCK_SIZE -1;
        if(knownsToCopy > 0){
            memcpy(dictInput+paddingStart, recovered + recoveredCount - knownsToCopy,knownsToCopy);
        }

        for(int i=0;i<256;i++){
            dictInput[BLOCK_SIZE -1] = (unsigned char)i;

            int tmp1 = 0;
            unsigned char* dictCipher = oracle(dictInput, BLOCK_SIZE, &tmp1);

            unsigned char* challengeInput = calloc(prefixLength, 1);
            memset(challengeInput, 'A', prefixLength);

            int challengeLen = 0;
            unsigned char* challengeCipher = oracle(challengeInput,prefixLength,&challengeLen);

            if(blocksEqual(dictCipher, challengeCipher+(blockIndex * BLOCK_SIZE))){
                byteFound = (unsigned char)i;
                match = true;
                free(dictCipher);
                free(challengeInput);
                free(challengeCipher);
                break;
            }
        }
        if(!match)break;
        recovered[recoveredCount] = byteFound;
        recoveredCount++;
        printf("%c",byteFound);
    }
    
    return 0;
}