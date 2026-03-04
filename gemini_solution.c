
// This solution does things that could do outside of the for(int i=0; i<256) in the loop. I've programmed it so that doesn't happen

while (recoveredCount < totalLength) {
    // 1. Calculate how much padding we need to push the target byte 
    // to the end of the 16-byte block
    size_t prefixLength = BLOCK_SIZE - (recoveredCount % BLOCK_SIZE) - 1;
    size_t blockIndex = recoveredCount / BLOCK_SIZE;

    unsigned char byteFound = 0;
    bool match = false;

    // 2. The Dictionary Phase
    // We create a block that looks like: [Padding] + [Already Recovered] + [Guess]
    unsigned char* dictInput = calloc(BLOCK_SIZE, 1);
    
    // Fill the buffer with the last 15 bytes of "known" context
    // This shifts as we move through the message
    for (int i = 0; i < 256; i++) {
        // Construct the input: 
        // If we have "ABC", and we want the 4th byte, input is "AAAAAAAAAAAAABC" + guess
        int paddingStart = (recoveredCount < BLOCK_SIZE) ? (BLOCK_SIZE - 1 - recoveredCount) : 0;
        memset(dictInput, 'A', paddingStart);
        
        // Fill in what we know so far
        int knownsToCopy = (recoveredCount < BLOCK_SIZE) ? recoveredCount : BLOCK_SIZE - 1;
        if (knownsToCopy > 0) {
            memcpy(dictInput + paddingStart, recovered + recoveredCount - knownsToCopy, knownsToCopy);
        }
        
        // Add the guess at the very end of the block
        dictInput[BLOCK_SIZE - 1] = (unsigned char)i;

        int outLen = 0;
        unsigned char* dictCipher = oracle(dictInput, BLOCK_SIZE, &outLen);
        
        // 3. The Challenge Phase
        // Now ask the oracle to encrypt just the padding
        unsigned char* challengeInput = calloc(prefixLength, 1);
        memset(challengeInput, 'A', prefixLength);
        
        int challengeLen = 0;
        unsigned char* challengeCipher = oracle(challengeInput, prefixLength, &challengeLen);

        // Compare the target block from the challenge with our dictionary block
        if (blockEquals(dictCipher, challengeCipher + (blockIndex * BLOCK_SIZE))) {
            byteFound = (unsigned char)i;
            match = true;
            free(dictCipher);
            free(challengeCipher);
            free(challengeInput);
            break; 
        }

        free(dictCipher);
        free(challengeCipher);
        free(challengeInput);
    }

    if (!match) break; // End of string or padding reached

    recovered[recoveredCount] = byteFound;
    recoveredCount++;
    printf("%c", byteFound); // Print as we go!
}
