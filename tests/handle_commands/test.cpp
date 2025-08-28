#include "CppUTest/TestHarness.h"
#include "CppUTestExt/MockSupport.h"

extern "C" {
    #include "handle_commands.h"
}

int mock_led_on(int quant, int *arg)
{
    mock().actualCall("led_on")
          .withParameter("quant", quant)
          .withMemoryBufferParameter("args", (const unsigned char*)arg, sizeof(int) * quant);

    return mock().intReturnValue(); 
}


TEST_GROUP(HandleCommands)
{
    void setup() 
    {
        init();
        add_comando((char*)"led_on", mock_led_on);
    }

    void teardown() 
    {
        // Deinitialize after each test
        mock().removeAllComparatorsAndCopiers();
        mock().clear();
    }
};

TEST(HandleCommands, CorrectParameters)
{
    char command[] = "led_on 5 7 8";
    int arg[] = {5, 7, 8};
    int quant = 3;

    mock().expectOneCall("led_on")
          .withParameter("quant", quant)
          .withMemoryBufferParameter("args", (const unsigned char*)arg, sizeof(arg))
          .andReturnValue(0);

    int result = comando(command);
    CHECK_EQUAL(0, result);
}

TEST(HandleCommands, MissingParameters)
{
    char command[] = "led_on";

    int result = comando(command);
    CHECK_EQUAL(-1, result);
}

TEST(HandleCommands, CommandNull)
{
    int result = comando(NULL);
    CHECK_EQUAL(-1, result);
}

TEST(HandleCommands, EmptyCommand)
{
    char command[] = "";

    int result = comando(command);
    CHECK_EQUAL(-1, result);
}

TEST(HandleCommands, CommandNotDeclared)
{
    char command[] = "leds_ons";

    int result = comando(command);
    CHECK_EQUAL(-1, result);
}

TEST(HandleCommands, MaxCommands)
{
    int maxCommands = 10;
    int result = 0;
    
    for (int i = 0; i < maxCommands; i++) {
        char command[] = "led_on";
        result = add_comando(command, mock_led_on);
    }
    
    CHECK_EQUAL(-1, result);
}