#include <gtest/gtest.h>
#include <sstream>
#include <fstream>
#include "employee.h"


TEST(EmployeeTest, InputOperatorTest) {
    std::istringstream in("1 Ivan 40.5");
    employee e;
    in >> e;
    EXPECT_EQ(e.num, 1);
    EXPECT_STREQ(e.name, "Ivan");
    EXPECT_DOUBLE_EQ(e.hours, 40.5);
}

TEST(EmployeeTest, InputOperatorLongNameThrowException) {
    std::istringstream in("1 Ivannnnnnnnnnnnnn 40.5");
    employee e;
    EXPECT_THROW(in >> e, std::invalid_argument);
}


TEST(EmployeeTest, OutputOperatorTest) {
    employee e{ 1, "Ivan", 40.5 };
    std::ostringstream out;
    out << e;
    EXPECT_EQ(out.str(), "1 Ivan 40.5 ");
}


TEST(EmployeeTest, ReadBinaryTest) {
    employee e1{ 1, "Ivan", 40.5 };

  
    std::ofstream out("test.bin", std::ios::binary | std::ios::trunc);
    out.write(reinterpret_cast<const char*>(&e1.num), sizeof(e1.num));
    out.write(e1.name, sizeof(e1.name));
    out.write(reinterpret_cast<const char*>(&e1.hours), sizeof(e1.hours));
    out.close();

   
    std::ifstream in("test.bin", std::ios::binary);
    employee e2;
    ASSERT_TRUE(e2.readBinary(in));

    EXPECT_EQ(e2.num, e1.num);
    EXPECT_STREQ(e2.name, e1.name);
    EXPECT_DOUBLE_EQ(e2.hours, e1.hours);
}