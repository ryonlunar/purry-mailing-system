#include "mesinkata.h"
#include "mesinkarakter.h"

boolean EndWord;
Word currentWord;

void IgnoreBlanks(){
    while (currentChar == BLANK) {
        ADV();
    }
};

void STARTWORD(){
    START();
    IgnoreBlanks();
    if (currentChar == MARK) {
        EndWord = true;
    } else {
        EndWord = false;
        CopyWord();
    }
};

void ADVWORD(){
    IgnoreBlanks();
    if (currentChar == MARK) {
        EndWord = true;
    } else {
        CopyWord();
        IgnoreBlanks();
    }
};

void CopyWord(){
    currentWord.Length = 0;
    while (currentChar != BLANK && currentChar != MARK){
        if (currentWord.Length < NMax){
            currentWord.TabWord[currentWord.Length] = currentChar;
            currentWord.Length++;
        }
        ADV();
    }
    currentWord.TabWord[currentWord.Length] = '\0';
};

void printWord(Word word){
    for (int i = 0; i < word.Length; i++){
        printf("%c", word.TabWord[i]);
    }
};

boolean strcomp(char *str1, char *str2, int comparedLength){
    int i = 0;
    while (str1[i] != '\0' || str2[i] != '\0'){
        if (str1[i] != str2[i]){
            return false;
        }
        i++;
    }

    if (comparedLength != i){
        return false;
    }

    return true;
};

void cpyStringToWord (char *value, Word *Output, boolean check_newline){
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

void lowerCase (char *value){
    int i = 0;
    while (value[i] != '\0'){
        if (value[i] >= 'A' && value[i] <= 'Z'){
            value[i] += 32;
        }
        i++;
    }
    value[i] = '\0';
    // printf("lower input :%s\n", value);
};

void intToChar(int n, char *buffer){
    snprintf(buffer, 10, "%d", n);
};

int charToInt(char *buffer){
    int n = 0;
    int i = 0;
    while (buffer[i] != '\0'){
        n = n * 10 + (buffer[i] - '0');
        i++;
    }
    return n;
};


void inputCommand(char *message, Word *input){
    int i = 0;
    printf("%s", message);
    cpyStringToWord(" ", input, false);
    STARTWORD();
    while (!EndWord){
        i++;
        cpyStringToWord(currentWord.TabWord, input, false);
        ADVWORD();
    }
    if(i>1){
        cpyStringToWord(" ", input, false);
    }
    ADV();
};

void inputLongCommand(char * message, Word *input){
    int i = 0;
    printf("%s", message);
    START();
    IgnoreBlanks();
    while (currentChar != MARK){
        input->TabWord[i] = currentChar;
        ADV();
        if(i < NMax){
            i++;
        }
    }
    input->TabWord[i] = '\0';
    input->Length = i;
    ADV();
};

void inputLongCommandCountWord(char * message, Word *input, int *wordcount){
    *wordcount = 0;
    int i = 0;
    printf("%s", message);
    START();
    IgnoreBlanks();
    while (currentChar != MARK){
        if (currentChar == BLANK){
            *wordcount += 1;
        }
        input->TabWord[i] = currentChar;
        ADV();
        if(i < NMax){
            i++;
        }
    }
    input->TabWord[i] = '\0';
    input->Length = i;
    *wordcount += 1;
    ADV();
};

void truncate_string(const char *input, char *output, int max_length) {
    int i = 0;
    for (i = 0; i < max_length - 3 && input[i] != '\0'; i++) {
        output[i] = input[i];
        // printf("%c ", output[i]);
    }

    if (input[i] != '\0') {
        output[i++] = '.';
        output[i++] = '.';
        output[i++] = '.';
    }

    output[i] = '\0';
    // printf("output: %s\n", output);
}

// Function to parse the input manually
void parseCommand(Word *input, char *command, char *parameter, int *email_id) {
    int i = 0, j = 0;

    while (i < input->Length && input->TabWord[i] != ' ') {
        command[j++] = input->TabWord[i++];
    }
    command[j] = '\0'; 

    // Skip the space
    while (i < input->Length && input->TabWord[i] == ' ') {
        i++;
    }

    j = 0;
    while (i < input->Length) {
        parameter[j++] = input->TabWord[i++];
    }
    parameter[j] = '\0'; 

    // Extract the email ID manually
    *email_id = 0;
    if (parameter[0] == 'E' && parameter[1] == 'M' && parameter[2] == 'A' && parameter[3] == 'I' && parameter[4] == 'L') {
        for (j = 5; parameter[j] != '\0'; j++) {
            if (parameter[j] >= '0' && parameter[j] <= '9') {
                *email_id = (*email_id * 10) + (parameter[j] - '0');
            } else {
                *email_id = -1; // Invalid format
                break;
            }
        }
    } else {
        *email_id = -1; // Invalid parameter format
    }
}

void parseCommandEmail(Word *input, char *command, char *email) {
    int i = 0, j = 0;

    // Extract the command (before the first space)
    while (i < input->Length && input->TabWord[i] != ' ') {
        command[j++] = input->TabWord[i++];
    }
    command[j] = '\0'; // Null-terminate the command

    // Skip spaces
    while (i < input->Length && input->TabWord[i] == ' ') {
        i++;
    }

    // Extract the email (parameter after the space)
    j = 0;
    while (i < input->Length) {
        email[j++] = input->TabWord[i++];
    }
    email[j] = '\0'; // Null-terminate the email

    // Remove trailing semicolon if present
    if (email[j - 1] == ';') {
        email[j - 1] = '\0';
    }
}

boolean isStringEmpty(char *value){
    if(value[0] == '\0' || value[0] == '\n'){
        return true;
    }

    int i = 0;
    while (value[i] != '\0'){
        if (value[i] != ' ' || value[i] != '\n'){
            return false;
        }
        i++;
    }
    return true;
}

Word concatWords(Word word1, Word word2) {
    Word result;
    result.Length = 0;

    // Salin word1 ke result
    for (int i = 0; i < word1.Length; i++) {
        result.TabWord[result.Length++] = word1.TabWord[i];
    }

    // Salin word2 ke result
    for (int i = 0; i < word2.Length; i++) {
        result.TabWord[result.Length++] = word2.TabWord[i];
    }

    // Tambahkan null-terminator
    result.TabWord[result.Length] = '\0';

    return result;
}

// Function to calculate string length manually
int getStringLength(const char *str) {
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    return length;
}

void printBorderLine(const char * cornerLeft, const char * cornerRight, const char * lineChar, int width) {
    printf(GRN "%s", cornerLeft); // Left corner
    for (int i = 0; i < width; i++) {
        printf("%s", lineChar); // Line character
    }
    printf("%s\n" RESET, cornerRight); // Right corner
}

void printBorderLineColor(const char *cornerLeft, const char *cornerRight, const char *lineChar, int width, const char *format) {
    printf("%s%s", format, cornerLeft); // Apply the format and print the left corner
    for (int i = 0; i < width; i++) {
        printf("%s", lineChar); // Print the line characters
    }
    printf("%s\n" RESET, cornerRight); // Print the right corner and reset formatting
}