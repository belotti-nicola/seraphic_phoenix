#include "seraphic_phoenix.h"
#include "internal/sp_utils.h"

#include "test_utils.h"

#include <string.h>

int main()
{
    sp_csvreader_t csvReader = {0};

    char buff[128] = {0};
    
    get_executable_directory(buff,128);
    strcat(buff,"/test_data/sp_simple_test.csv");

    sp_csvreader_open(&csvReader,buff);
    
    if(sp_csvreader_next(&csvReader) == false)
    {
        TRACE_ERROR_POSITION();
        TEST_INFO("Error opening: %s",buff);
        return 1;
    }

    if(csvReader.records_size != 3)
    {
        TRACE_ERROR_POSITION();
        TEST_INFO("records_size: %ld",csvReader.records_size);
        return 1;
    }

    if(strcmp(csvReader.records[0],"usr") != 0)
    {
        TRACE_ERROR_POSITION();
        TEST_INFO("strcmp fail: %s",csvReader.records[0]);
        return 1;
    }

    if(strcmp(csvReader.records[1],"aa") != 0)
    {
        TRACE_ERROR_POSITION();
        TEST_INFO("strcmp fail: %s",csvReader.records[1]);
        return 1;
    }

    if(strcmp(csvReader.records[2],"mm") != 0)
    {
        TRACE_ERROR_POSITION();
        TEST_INFO("strcmp fail: %s",csvReader.records[2]);
        return 1;
    }
    
    if(sp_csvreader_next(&csvReader) == true)
    {
        TRACE_ERROR_POSITION();
        TEST_INFO("sp_csvreader_next fail: there is more than one record");
        return 1;
    }

    sp_csvreader_close(&csvReader);

    return 0;
}