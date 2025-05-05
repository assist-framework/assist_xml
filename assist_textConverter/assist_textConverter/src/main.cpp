
#include <iostream>
#include <assist/core/helper/Scheduler.h>
#include <assist/xml/XMLFactory.h>


int main(int argc, char* argv[]) {



    assist::core::helper::Scheduler::start();
    std::cout << "End main thread for code conversion..." << std::endl;
    return 0;
}