#include "user.h"
#include "stdio.h"
#include "draftemail.h"
#include "listdin.h"
#include "mesinkata.h"
#include "mesinkarakter.h"
#include "liststatik.h"


void loadData(){
    ListDin draft_email_data;
    ListStatik user_data;
    int n_draft_email;
    int n_user;

    CreateListDin(&draft_email_data, 100);
    CreateListStatik(&user_data);

    readDraftEmailCFG(&draft_email_data, &n_draft_email);
    readUserCFG(&user_data);

}