#include <iostream>
#include <vector>
#include <string>

size_t split(const std::string &str,const std::string &step,std::vector<std::string> &result)
{
    size_t fast=0,slow=0;
    while(slow<str.size())
    {
        fast=str.find(step,slow);
        if(fast==std::string::npos)
        {
            result.push_back(str.substr(slow));
            return result.size();
        }

        if(fast==slow)
        {
            slow=fast+step.size();
            continue;
        }

        result.push_back(str.substr(slow,fast-slow));
            slow=fast+step.size();

    }

    return result.size();
}

int main()
{
    std::string a="..r...1rrwe.r..335";
    std::vector<std::string> result;
    split(a,".",result);
    for(auto re:result)
    {
        std::cout<<re<<std::endl;
    }
    return 0;
}