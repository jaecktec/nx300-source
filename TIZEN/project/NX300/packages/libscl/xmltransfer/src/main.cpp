/*#include "main_entry_transfer.h"*/
#include "modifier_decoration_transfer.h"
#include "label_properties_transfer.h"
#include "input_mode_configure_transfer.h"
#include "layout_transfer.h"
#include <stdio.h>
#include <unistd.h>
FILE *log_fp;
char xmlfiles_improve[_POSIX_PATH_MAX] = {0};
int main(){

    /*Open Log FILE*/
    const char* pwd = getenv("PWD");
    if (pwd == NULL) {
        printf("PWD is null\n");
        return -1;
    }

    char log_path[_POSIX_PATH_MAX] = {0};
    snprintf(log_path, _POSIX_PATH_MAX,  "%s/%s", pwd, "xmltransfer_log.txt");
    log_fp = fopen(log_path, "a+");
    if (!log_fp){
        printf("Can not open log_fp\n");
        return -1;
    }

    snprintf(xmlfiles_improve, _POSIX_PATH_MAX, "%s/%s", pwd, "xmlfiles_improve");
    if ( 0 != access(xmlfiles_improve, F_OK)) {
        if ( 0 != mkdir(xmlfiles_improve, 0777)) {
            perror(xmlfiles_improve);
            fclose(log_fp);
            return -1;
        }
    }

    if ( 0 != access(xmlfiles_improve, W_OK)) {
        perror(xmlfiles_improve);
        fclose(log_fp);
        return -1;
    }

    //Main_Entry_toXML();
    printf("Begin transfer Input Mode Configure...\n");
    Input_mode_configure_toXML();

    printf("Begin transfer Layouts...\n");
    Layouts_toXML();

    printf("Begin transfer Key label properties...\n");
    Key_label_properties_toXML();

    printf("Begin transfer Modifier decoration...\n");
    Modifier_decoration_toXML();


    fclose(log_fp);
    printf("Success...\n");
    return 0;
}
