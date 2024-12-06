#include "mesinkatafile.h"

boolean EndWordFILE;
Word currentWordFILE;

void IgnoreBlanksFILE(){
    while (currentCharFILE == BLANKFILE && EOPFILE == false){
        ADVFILE();
    }
};

void STARTWORDFILE(char * path){
    STARTFILE(path);
    IgnoreBlanksFILE();
    CopyWordFILE();
};

void ADVWORDFILE(){
    IgnoreBlanksFILE();
    CopyWordFILE();
    // IgnoreBlanksFILE();
};

void CopyWordFILE(){
    int i=0;
      while((currentCharFILE != BLANKFILE) && (i < NMaxFILE)){
        if(currentCharFILE == '\\'){
            currentWordFILE.TabWord[i] = '\n';
         }else{
            currentWordFILE.TabWord[i] = currentCharFILE;
         }
         ADVFILE();
         if(i < NMaxFILE){
            i++;
         }
      }
      currentWordFILE.Length = i;
      currentWordFILE.TabWord[i] = '\0';
};

boolean strcompFILE(char *str1, char *str2){
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0'){
        if (str1[i] != str2[i]){
            return false;
        }
        i++;
    }
    return str1[i] == '\0' && str2[i] == '\0';
};

void cpyStringToWordFILE(char *value, Word *Output, boolean check_newline){
    int i = 0;
    if (check_newline){
        while (value[i] != '\0' && value[i] != '\n'){
            Output->TabWord[i] = value[i];
            i++;
        }
    }
    else{
        while (value[i] != '\0'){
            Output->TabWord[i] = value[i]; 
            i++;
        }
    }
    if (i != 0){
        Output->TabWord[i] = '\0';
    }
    Output->Length = i;
}

void lowerCaseFILE(char *value){
    int i = 0;
    while (value[i] != '\0'){
        if (value[i] >= 'A' && value[i] <= 'Z'){
            value[i] += 32;
        }
        i++;
    }
    value[i] = '\0';
};

void intToCharFILE(int n, char *buffer){
    snprintf(buffer, 10, "%d", n);
};

void printWordFILE(Word word){
    for (int i = 0; i < word.Length; i++){
        printf("%c", word.TabWord[i]);
    }
};

int wordToIntFILE(Word word){
    int result = 0;
    boolean isNegative = false;
    for (int i = 0; i < word.Length; i++){
        if(word.TabWord[i] == '-'){
            isNegative = true;
        }
        else{
            result = result * 10 + (word.TabWord[i] - '0');
        }
    }
    return result * (isNegative ? -1 : 1);
};

void wordToStringFILE(Word word, char *buffer){
    for (int i = 0; i < word.Length; i++){
        buffer[i] = word.TabWord[i];
    }
    buffer[word.Length] = '\0';
};

boolean wordToBooleanFILE(Word word){
    if (strcompFILE(word.TabWord, "true") || wordToIntFILE(word) == 1){
        return true;
    }
    else if (strcompFILE(word.TabWord, "false") || wordToIntFILE(word) == 0){
        return false;
    }
    else{
        return false;
    }
};

void copyWordwWordFILE(Word *Output , Word *Input){
    int i = 0;
    while (i < Input->Length){
        // printf("%c", Input->TabWord[i]);
        Output->TabWord[i] = Input->TabWord[i];
        i++;
    }
    Output->TabWord[Input->Length] = '\0';
    Output->Length = i;
    Output->TabWord[i] = '\0';
};

// DateTime wordToDateTime(Word word){
    
// }

boolean wordcompFILE(Word word1, Word word2){
    if (word1.Length != word2.Length){
        return false;
    }
    for (int i = 0; i < word1.Length; i++){
        if (word1.TabWord[i] != word2.TabWord[i]){
            return false;
        }
    }
    return true;
}

DateTime wordToDateTimeFILE(Word word){
    DateTime result;
    createEmptyDateTime(&result);
    int i = 0;
    while (word.TabWord[i] != '-'){
        result.year = result.year * 10 + (word.TabWord[i] - '0');
        i++;
    }
    i++;
    // printWordFILE(word);

    while (word.TabWord[i] != '-'){
        result.month = result.month * 10 + (word.TabWord[i] - '0');
        i++;
    }
    i++;

    while (word.TabWord[i] != ' '){
        result.day = result.day * 10 + (word.TabWord[i] - '0');
        i++;
    }
    i++;

    while (word.TabWord[i] != ':'){
        result.hour = result.hour * 10 + (word.TabWord[i] - '0');
        i++;
    }
    i++;

    while (word.TabWord[i] != ':'){
        result.minute = result.minute * 10 + (word.TabWord[i] - '0');
        i++;
    }
    i++;

    while (i < word.Length){
        result.second = result.second * 10 + (word.TabWord[i] - '0');
        i++;
    }
    return result;
}

void addPathToFILE(Word word, char *path){
    int i = 0;
    while (i < word.Length){
        path[i] = word.TabWord[i];
        i++;
    }
    path[i] = '\0';
}

void customStrcpy(char *destination, const char *source) {
    while (*source) {  // Copy until we reach the null terminator
        *destination = *source;
        destination++;
        source++;
    }
    *destination = '\0';  // Add the null terminator to the destination
}