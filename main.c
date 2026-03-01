#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
unsigned char base64ToRaw[64] = {
    ['A'] = 0,
    ['B'] = 1,
    ['C'] = 2,
    ['D'] = 3,
    ['E'] = 4,
    ['F'] = 5,
    ['G'] = 6,
    ['H'] = 7,
    ['I'] = 8,
    ['J'] = 9,
    ['K'] = 10,
    ['L'] = 11,
    ['M'] = 12,
    ['N'] = 13,
    ['O'] = 14,
    ['P'] = 15,
    ['Q'] = 16,
    ['R'] = 17,
    ['S'] = 18,
    ['T'] = 19,
    ['U'] = 20,
    ['V'] = 21,
    ['W'] = 22,
    ['X'] = 23,
    ['Y'] = 24,
    ['Z'] = 25,
    ['a'] = 26,
    ['b'] = 27,
    ['c'] = 28,
    ['d'] = 29,
    ['e'] = 30,
    ['f'] = 31,
    ['g'] = 32,
    ['h'] = 33,
    ['i'] = 34,
    ['j'] = 35,
    ['k'] = 36,
    ['l'] = 37,
    ['m'] = 38,
    ['n'] = 39,
    ['o'] = 40,
    ['p'] = 41,
    ['q'] = 42,
    ['r'] = 43,
    ['s'] = 44,
    ['t'] = 45,
    ['u'] = 46,
    ['v'] = 47,
    ['w'] = 48,
    ['x'] = 49,
    ['y'] = 50,
    ['z'] = 51,
};*/

int getRawByteLengthFromBase64String(unsigned char* base64String){
    int base64StringLength = strlen(base64String);
    int rawBytesLength = (base64StringLength/4)*3;

    /* ---- HANDLE PADDING ---- */
    if(base64String[base64StringLength-1] == '=')
        rawBytesLength--;
    if(base64String[base64StringLength-2] == '=')
        rawBytesLength--;
    /* ------------------------ */
    return rawBytesLength;
}

unsigned char* convertBase64ToRawBytes(unsigned char* base64String){
    unsigned char base64ToRaw[122];
    for(int i=0;i<26;i++){
        base64ToRaw['A'+i] = i;
    }
    for(int i=0;i<26;i++){
        base64ToRaw['a'+i] = 26+i;
    }
    for(int i=0;i<10;i++){
        base64ToRaw['0'+i] = 52+i;
    }
    base64ToRaw['+'] = 62;
    base64ToRaw['/'] = 63;
    



    int base64StringLength = strlen(base64String);

    int rawBytesLength = getRawByteLengthFromBase64String(base64String);

    unsigned char* rawBytes = malloc(rawBytesLength);
    int j=0;
    for(int i=0;i<base64StringLength;i+=4){
        unsigned char b1 = base64String[i];
        unsigned char b2 = base64String[i+1];
        unsigned char b3 = base64String[i+2];
        unsigned char b4 = base64String[i+3];

        unsigned char firstByte =
            (base64ToRaw[b1] << 2) |
            (base64ToRaw[b2] >> 4);

        rawBytes[j++] = firstByte;

        if(b3 != '='){   // only produce second byte if not padded
            unsigned char secondByte =
                (base64ToRaw[b2] << 4) |
                (base64ToRaw[b3] >> 2);

            rawBytes[j++] = secondByte;
        }

        if(b4 != '='){   // only produce third byte if not padded
            unsigned char thirdByte =
                (base64ToRaw[b3] << 6) |
                base64ToRaw[b4];

            rawBytes[j++] = thirdByte;
        }
    }
    return rawBytes;
}

/*unsigned char* convertBase64ToHex(unsigned char* base64String){
    
    int rawBytesLength = (strlen(base64String)/4)*3;
    unsigned char* rawBytes = convertBase64ToRawBytes(base64String);
    unsigned char* hexString = convertRawBytesToHex(rawBytes, rawBytesLength);
    return hexString;
}*/

int main(int argc, char* argv[]){
    unsigned char* result = convertBase64ToRawBytes("AAAA\0");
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
    free(result);

    return 0;
}