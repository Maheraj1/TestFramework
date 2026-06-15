#pragma once

#include <functional>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

#ifndef Test_MJP
#define DefineTestCategory(name) Test::TestCategory testCat_##name = Test::TestCategory(#name);
#define GetTestCategory(category_name) testCat_##category_name
#define Test_MJP
#define CONSOLE_RED (std::string)"\e[31m"
#define CONSOLE_GREEN (std::string)"\e[32m"
#endif

namespace Test {
    struct TestCase {
        std::string name;
        std::string description;
        std::function<bool()> testFunction;
    };
    class TestCategory {
        public:
        
        inline TestCategory(std::string name)
         :name(name) {}
        
        inline void RunTests() {
            int passed = _testCases.size();
            for (TestCase& testcase : _testCases) {
                std::cout << "\r\e[35mRunning Test: \e[34m" << testcase.name << "\e[35m Status: \e[33mPending" << std::flush;
                
                bool output = testcase.testFunction();
                
                std::cout << "\r\e[35mRunning Test: \e[34m" << testcase.name << "\e[35m Status: " 
                << (output ? (CONSOLE_GREEN) + "Passed": (CONSOLE_RED) + "Failed")
                << "\e[0m " << std::endl;

                if (!output) {passed--;}
            }
            std::cout << "\e[33mPassed Test: " << passed << "/" << _testCases.size() << "\e[0m" << std::endl;
        }

        void inline AddTestCase(std::string name, std::string description, std::function<bool()> testFunction) {
            _testCases.push_back({name, description, testFunction});
        }
        private:
            std::string name;
            std::vector<TestCase> _testCases;
    };
}
