#include <seraphic_phoenix.h>
#include <string.h>

#include "test_utils.h"

#define BUFF_SIZE 128

int main()
{
    char buff[BUFF_SIZE] = {0};

    sp_csvreader_t csvReader = {0};
    
    get_executable_directory(buff,BUFF_SIZE);
    strcat(buff,"/test_data/sp_simple_test.csv");

    if(sp_csvreader_open(&csvReader,buff) == false)
    {
        SP_TEST_INFO("Error opening: %s",buff);
        return 1;
    }

    sp_csvreader_close(&csvReader);  
    

    return 0;
}