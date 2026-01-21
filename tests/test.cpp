#include <cstddef>
#include <gtest/gtest.h>
#include <LittleSocket.hpp>
#include <string>

using namespace std;

TEST(ArithmeticTest, AddTest)
{
    ASSERT_EQ(3, 1 + 2);
}

TEST(ConnectionTest, SimpleTest)
{
    string example = "Hello world!";
    LittleSocket socket(9042);
    auto cnx = socket.listen();
    string text = cnx->read();
    cout << "Answer is: "<< text << endl;
    bool verify = text == example;
    if(verify)
        cnx->write("Correct.");
    else
        cnx->write("Incorrect.");

    ASSERT_TRUE(verify);
    cnx->close();
    socket.close();
}

int main(int argc, char ** argv)
{
    ::testing::InitGoogleTest(&argc,argv);
    return RUN_ALL_TESTS();
}