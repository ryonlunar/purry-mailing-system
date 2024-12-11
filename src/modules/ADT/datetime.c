#include "datetime.h"
#include <stdlib.h>

void createEmptyDateTime(DateTime *dt){
    (*dt).year = 0;
    (*dt).month = 0;
    (*dt).day = 0;
    (*dt).hour = 0;
    (*dt).minute = 0;
    (*dt).second = 0;
}

void setToCurrentTime(DateTime *dt){
    struct tm* ptr;
    time_t t;
    t = time(NULL);
    ptr = localtime(&t);

    (*dt).year = ptr->tm_year + 1900;
    (*dt).month = ptr->tm_mon+1;
    (*dt).day = ptr->tm_mday;
    (*dt).hour = ptr->tm_hour;
    (*dt).minute = ptr->tm_min;
    (*dt).second = ptr->tm_sec;
}

boolean isEarlierThan(DateTime dt1, DateTime dt2){
    // membandingkan tahun
    if(dt1.year < dt2.year){
        return true;
    }else if(dt1.year > dt2.year){
        return false;
    }else{

        // membandingkan bulan
        if(dt1.month < dt2.month){
            return true;
        }else if(dt1.month > dt2.month){
            return false;
        }else{

            // membandingkan tanggal harinya
            if(dt1.day < dt2.day){
                return true;
            }else if(dt1.day > dt2.day){
                return false;
            }else{

                // membandingkan jam
                if(dt1.hour < dt2.hour){
                    return true;
                }else if(dt1.hour > dt2.hour){
                    return false;
                }else{
                    
                    // membandingkan menit
                    if(dt1.minute < dt2.minute){
                        return true;
                    }else if(dt1.minute > dt2.minute){
                        return false;
                    }else{

                        // membandingkan detik
                        if(dt1.second < dt2.second){
                            return true;
                        }else{
                            return false;
                        }
                    
                    }
                
                }

            }

        }

    }
}

void printDateTime(DateTime dt){
    printf("%04d-%02d-%02d %02d:%02d:%02d", dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second);
}

char *dateTimeToString(DateTime dt){
    char *str = (char *)malloc(20 * sizeof(char));
    sprintf(str, "%04d-%02d-%02d %02d:%02d:%02d", dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second);
    return str;
};