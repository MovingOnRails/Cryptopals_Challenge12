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