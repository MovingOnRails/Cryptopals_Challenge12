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

        size_t blockIndex = recoveredCount/BLOCK_SIZE;
        /* Ax7 U0              prefixLen = 8 - 0%8 - 1 = 7
        *  Ax6 U0 U1           prefixLen = 8 - 1%8 - 1 = 6
        *  ...
        *  Ax1 U0U1U2U3U4U5U6  prefixLen = 8 - 6%8 - 1 = 1
        *  U0 ... U7 =         prefixLen = 8 - 7%8 - 1 = 0
        */
        size_t prefixLength = BLOCK_SIZE- (recoveredCount%BLOCK_SIZE) - 1;


        unsigned char* craftedMessage = calloc(prefixLength+1,sizeof(unsigned char));
        memset(craftedMessage,'A',prefixLength);

        // AAAAAAA X
        // AAAAAAU X
        memcpy(craftedMessage+prefixLength,recovered,BLOCK_SIZE-prefixLength-1);

        unsigned char dict[256][BLOCK_SIZE];
        for(int i=0;i<256;i++){
            craftedMessage[15] = i;
            int tmp1=0;
            unsigned char* ciphertext = oracle(craftedMessage, 16, &tmp1);
            memcpy(dict[i],ciphertext+BLOCK_SIZE*blockIndex,BLOCK_SIZE);
            free(ciphertext);
        }
        free(craftedMessage);
        unsigned char* craftedMessage2 = calloc(prefixLength+1,sizeof(unsigned char));
        memset(craftedMessage2,'A',prefixLength);

        unsigned char byte;
        int tmp2 = 0;
        unsigned char* ciphertext = oracle(craftedMessage2, 15, &tmp2);
        for(int i=0;i<256;i++){
            if(blockEquals(ciphertext+(BLOCK_SIZE*blockIndex),dict[i])){
                byte = i;
                break;
            }
        }
        recovered[recoveredCount] = byte;
        recoveredCount++;

    }
    
    return 0;
}