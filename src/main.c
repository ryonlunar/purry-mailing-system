#include "stdio.h"
#include "modules/ADT/mesinkarakter.h"
#include "modules/ADT/mesinkata.h"
#include "modules/ADT/user.h"
#include "modules/ADT/listuserstatik.h"
#include "modules/ADT/listdindraft.h"
#include "modules/ADT/prioqueue.h"
#include "modules/Menu/userAuth.h"
#include "modules/Menu/load.h"
#include "modules/Menu/buatdraft.h"
#include "modules/Menu/inbox.h"
#include "modules/Menu/statuskepentingan.h"
#include "modules/Menu/save.h"
#include "modules/Menu/notifikasi.h"
#include "modules/Menu/style.h"
#include "modules/Menu/jadwalkesibukan.h"

void printLogo() {
    char *logo = 
        "\n\n\n\n\n\n\n\n\n\n" 
        "                                                                                                                                                                                                    \n"
        "                                                                                                                                                                                                    \n"
        "                                                                                                                                                                                                    \n"
        "                         .,,,,,                                                                                                                                                                     \n"
        "                      ,,,,,,,,,,,,,,,,,,,,,,                                                                                                                                                         \n"
        "                      ,,,,,,,,,,,,,,,,,,,,,,,                                                                                                                                                        \n"
        "                      ,,,,,,,,,,,,,,,,,,,,,,                                                                                                                                       (((((( ((/   ((    \n"
        "              ,,,,,,,                        ,,,,,,,,,                                                                                                                               ((   ((((*(((     \n"
        "                ,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,              (((((((((((((                                                    ((((((       /((((((                ((((   ((((     ((   (( (( ((   \n"
        "                 #####,,,,,,,,,,,,,,,,,,,,,,,#####              (((((    (((((  ((((    ((((   (((( (((  (((( ((( (((((    ((((( (((((((     ((((((((     (((((/            ((((                   \n"
        "                 ///(#######,,,,,,,,,,#########///              (((((    (((((  ((((    ((((   ((((((((  ((((((((  ((((    ((((  (((( (((   (((((((((  ((((( (((((   ((((   ((((                   \n"
        "                 ///////###################///////              (((((((((((((   ((((    ((((   ((((      ((((       ((((  ((((   ((((  ((( (((( (((((      (((((((   ((((   ((((                   \n"
        "          #######///////////###########///////////              (((((           ((((    ((((   ((((      ((((        ((((((((    ((((   ((((((  (((((  ((((.  ((((   ((((   ((((                   \n"
        "         #(((((((///////////(##########///////////              (((((           ((((((((((((   ((((      ((((         ((((((     ((((    ((((   (((((  ((((  (((((   ((((   ((((                   \n"
        "           ######/////////###############/////////              (((((              (((  ((((   ((((      ((((          ((((      ((((           (((((    ((((  (((   ((((   ((((                   \n"
        "            (((((//////#####################//////                                                                  ((((((                                                                                     \n"
        "              ###///(##########################///                                                                                                                                                            \n"
        "                                                                                                                                                                                                    \n"
        "                                                                                                                                                                                                    \n"
        "                                                                                                                                                                                                    \n"
        "\n\n\n\n\n\n\n\n\n\n" ;
    printf("%s\n", logo);
}

void printWelcome(){
    char *logo =
"\n\n\n\n\n\n\n\n\n\n" 
"    ,@@@@@@    @@@@@@@@   @@           @@@    /@@    @@@     @@,    @@@@@@@@@@            @@@@@@@       @@@    @@@@@@@@@@     @@/     @@    @@    @@@@@@@             @@@@@@@     @@@@@@@               \n"
"    @          @@         @@          @@ @&   /@ @  @#@@    @/ @        @@                @@    .@*    @@ @@       @@        @( @     @.@   @@   @*                   @@    &@      @@                  \n"
"     @@@@@     @@@@@@@&   @@         @@   @   /@  @@@ @@   @@  @@       @@                @@     @@   @@   @       @@       @@  @@    @. @* @@  @@                    @@     @@     @@                  \n"
"          @@   @@         @@         @@@@@@@  /@      @@  @@@@@@@@      @@                @@     @@   @@@@@@@      @@      @@@@@@@@   @.  @/@@  @@     @@             @@     @@     @@                  \n"
"    @     @@   @@         @@        @@     @@ /@      @@ .@      @#     @@                @@   %@@   @@     @@     @@      @      @%  @.   @@@   @@    @@             @@   @@@      @@                  \n"
"    @@@@@@@    @@@@@@@@   @@@@@@@@  @@       @@@       @@ @@       @@    @@                @@@@@@    @@      @@    @@      @       @   @    @@   @@@@@@@              @@@@@@      @@@@@@@              \n"
"                                                                                                                                                                                                       \n"
"                                                                                                                                                                                                       \n"
"                                                                @@@@@     .@     @@  @@@@@      @@@@&     @@      @@ @@@    @@@     @@      @@@@@@@    @@                                               \n"
"                                         (@#@@@@@@@@@@@@@@&&&   @@    @@  .@     @@  @@    @@   @@    @@    @    @@  @@@@  &@@@    @@@@        @@      @@                                               \n"
"                                         (@@@@#@@/,@@@@&#@@@&   @@    @@  .@     @@  @@    @@   @@    @@     @@.@    @@ @( @ @@   @@  @%       @@      @@                                               \n"
"                                         (@@@@#@@/***,@@#@@@&   @@@@@@    .@     @@  @@@@@@@    @@@@@@@       @@     @@  @@  @@  %@    @       @@      @@                                               \n"
"                                         (@@#@@@@/////@@@@%@&   @@         @     @@  @@    .@,  @@    @@      @@     @@      @@  @*    @@      @@      @@                                               \n"
"                                         (#@@@@@@@@@@@@@@@@@%   @@          @@@@@,   @@      @@ @@      @%    @@     @@      @@ @@      @@  @@@@@@@    @@@@@@@@    \n"
"\n\n\n\n\n\n\n\n\n\n" ;
    // printf(CLEAR_SCREEN);
    printf("%s\n", logo);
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

void showMainMenu() {
    const char *menuItems[] = {
        "quit                - Keluar dari aplikasi",
        "register            - Mendaftar pengguna baru",
        "login               - Masuk ke akun Anda",
        "logout              - Keluar dari akun Anda",
        "draft               - Membuka menu draf email",
        "inbox               - Membuka kotak masuk",
        "status_kepentingan  - Melihat status kepentingan email",
        "notifikasi          - Melihat notifikasi email",
        "save                - Menyimpan perubahan",
        "load                - Memuat perubahan",
        "displayls           - Menampilkan list user",
        "displaydin          - Menampilkan list draft email",
        "user                - Menampilkan user yang sedang login",
        "jadwal              - Membuka jadwal kesibukan"
    };
    const int menuLength = sizeof(menuItems) / sizeof(menuItems[0]);

    // Determine the maximum content width dynamically
    int maxContentWidth = 0;
    for (int i = 0; i < menuLength; i++) {
        int length = getStringLength(menuItems[i]);
        if (length > maxContentWidth) {
            maxContentWidth = length;
        }
    }
    // maxContentWidth++;

    // Add padding for borders
    int totalWidth = maxContentWidth + 4;

    // Print the border and title
    printBorderLine("╔", "╗", "═", totalWidth);
    printf(GRN "║ " RESET "%-*s" GRN "   ║\n" RESET, maxContentWidth, "PurryMail Main Menu");
    printBorderLine("╠", "╣", "═", totalWidth);

    // Print the menu items
    for (int i = 0; i < menuLength; i++) {
        printf(GRN "║ " RESET "%-*s" GRN "   ║\n" RESET, maxContentWidth, menuItems[i]);
    }
    // Print the bottom border
    printBorderLine("╚", "╝", "═", totalWidth);

    // Instruction text
    printf("\nMasukkan perintah sesuai nama (contoh: 'register;')\n");
}

int main(){
    
    printf(CLEAR_SCREEN); // Clear the screen
    //variable declarations
    boolean end_of_program = false;
    User current_user;
    createEmptyUser(&current_user);
    StatusKepentingan status_kepentingan;
    ListDin starred_email;

    //load config file at start
    loadUI();
    
    //clear stdin
    // while ((getchar()) != '\n');

    // printListDin(draft_email_data);
    // printList(user_data);

    // printf("currentChar: %c\n", currentChar);
    // printf("currentWord: %s\n", currentWord.TabWord);

    //fetch data status_kepentingan
    initStatusKepentingan(&status_kepentingan);
    updateStatusKepentingan(&status_kepentingan, draft_email_data);

    //fetch starred email after loading
    CreateListDin(&starred_email, listLengthDin(draft_email_data));
    for (int i = 0; i < listLengthDin(draft_email_data); i++){
        if (draft_email_data.buffer[i].star){
            insertLastDin(&starred_email, draft_email_data.buffer[i]);
        }
    }

    //initialize commands
    Word commands[100]; //ini nanti bakal ditambah lagi seiring bertambahnya command
    cpyStringToWord("quit", &commands[0], false);
    cpyStringToWord("register", &commands[1], false);
    cpyStringToWord("login", &commands[2], false);
    cpyStringToWord("logout", &commands[3], false);
    cpyStringToWord("draft", &commands[4], false);
    cpyStringToWord("inbox", &commands[5], false);
    cpyStringToWord("status_kepentingan", &commands[6], false);
    cpyStringToWord("save", &commands[7], false);
    cpyStringToWord("load", &commands[8], false);
    cpyStringToWord("notifikasi", &commands[9], false);

    //debugging commands
    cpyStringToWord("displayls", &commands[10], false);
    cpyStringToWord("displaydin", &commands[11], false);
    cpyStringToWord("user", &commands[12], false);
    cpyStringToWord("jadwal", &commands[13], false);

    //HELPPPPPPPPPPPPPPPPPPPPP
    cpyStringToWord("help", &commands[14], false);

    // printWelcome();
    printf("Silahkan login atau register untuk memulai!\n");
    // printf(BOLD BRIGHT_YELLOW"Ketik 'help;' untuk melihat menu bantuan\n"RESET);

    cpyStringToWord("0", &current_user.id, false);
    cpyStringToWord("", &current_user.email, false);
    cpyStringToWord("", &current_user.password, false);

    while (!end_of_program){
        PrioQueue daftar_inbox;  // Queue harus di refresh setiap kembali ke menu agar tidak terjadi duplikasi anjay
        CreatePrioQueue(&daftar_inbox);
        int func_id = -1; //func_id menyesuaikan index dari array commands
        int wordcount = 0;
        // showMainMenu();  
        printf(BOLD BRIGHT_YELLOW"\n\n\nKetik 'help;' untuk melihat menu bantuan\n"RESET);
        printf(BOLD GRN">> [~] "RESET);
        STARTWORD();

        while (!EndWord){
            
            lowerCase(currentWord.TabWord);
            wordcount++;
            ADVWORD();

        }

        if (wordcount == 1 && currentWord.Length > 1){
            for (int i = 0; i < 100; i++){
                if(strcomp(commands[i].TabWord, currentWord.TabWord, currentWord.Length)){
                    func_id = i;
                    break;
                }
            }
            printf(CLEAR_SCREEN);
            printLogo();
        }

        else{
            printf("Command tidak valid\n");
        }

        //clear stdin
        while ((getchar()) != '\n');
        // ADV();

        switch (func_id)
        {

        case 0:
            end_of_program = true;
            printf(CLEAR_SCREEN);
            printf(GRN BLINK"Terima kasih telah menggunakan PurryMail!\n" RESET);
            break;
        
        case 1:
            if (!strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda telah login pada " BG_BRIGHT_GREEN BOLD BLU "%s" RESET " untuk sesi ini\n", current_user.email.TabWord);
                break;
            }
            uRegister(user_data.contents, &n_user);
            break;

        case 2:
            if (!strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda telah login pada " BG_BRIGHT_GREEN BOLD BLU "%s" RESET " untuk sesi ini\n", current_user.email.TabWord);
                break;
            }
            uLogin(user_data.contents, &n_user, &current_user);

        //case 2 akan selalu panggil case 9!
        case 9:
            PrioQueue notif;
            CreatePrioQueue(&notif);
            notif = filterEmailMasuk(daftar_inbox, draft_email_data, current_user);
            notifikasi(notif, draft_email_data);  
            break;
        
        case 3:
            if (strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda belom login untuk sesi ini\n");
                break;
            }
            uLogout(&current_user);
            break;
        
        case 4:
            if (strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda belom login untuk sesi ini\n");
                break;
            }
            onOpenDraftEmail(current_user, user_data, n_user, &n_draft_email);
            updateStatusKepentingan(&status_kepentingan, draft_email_data);
            break;
        
        case 5:
            if (strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda belom login untuk sesi ini\n");
                break;
            }

            mainInbox(current_user, user_data, n_user, &draft_email_data);
            break;
        
        case 6:
            if (strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda belom login untuk sesi ini\n");
                break;
            }
            displayStatusKepentingan(status_kepentingan, n_user);
            break;
        
        case 7:
            if (strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda belom login untuk sesi ini\n");
                break;
            }
            saveUI();
            break;
        
        case 8:
            if (!strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda telah login pada " GRN "%s" RESET " untuk sesi ini, silahkan logout terlebih dahulu\n", current_user.email.TabWord);
                break;
            }
            loadUI();
            // while ((getchar()) != '\n');
            end_of_program = false;
            createEmptyUser(&current_user);
            break;

        //debugging commands
        case 10:
            printList(user_data);
            printf("\n");
            break;
        
        case 11:
            printListDin(draft_email_data);
            printf("\n");
            break;
        
        case 12:
            printf("Current User ID: ");
            printWord(current_user.id);
            printf("\nCurrent User Email: ");
            printWord(current_user.email);
            printf("\nCurrent User Password: ");
            printWord(current_user.password);
            printf("\n");
            break;

        case 13:
            if (strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                    printf("Maaf, Anda belom login untuk sesi ini\n");
                    break;
            }
            printf("Jadwal Kesibukan\n");
            jadwalKesibukanUI(current_user);
            break;

        case 14:
            showMainMenu();
            break;

        default:
            printf("Command tidak ditemukan!\n");
            break;
        }
    }

    fclose(stdin);
    return 0;
}