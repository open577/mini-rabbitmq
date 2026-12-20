#include "../../mqcommon/mq_file.h"
#include "../../mqcommon/mq_mylog.h"

int main()
{
    mymq::File file("a");
    // std::string read1;
    // file.read(read1);
    // DLOG("%s",read1.c_str());
    // DLOG("%s",read1.c_str());

    // char read2[10];
    // file.read(read2,3,4);
    // DLOG("%s",read2);

    // std::cout << file.createfile("aa") << std::endl;
    // std::cout << file.createdir("./aaa/bbb/test.h") << std::endl;

    // mymq::File::createfile("dd");
    // mymq::File::createdir("./aaa/nnn/fff/test.h");
    // mymq::File::removefile("dd");
    // std::cout<<mymq::File::removedir("aaa");

    file.rename("dd");
    std::cout<<mymq::File::parentdir("../../mqcommon/mq_mylog.h");
    return 0;
}