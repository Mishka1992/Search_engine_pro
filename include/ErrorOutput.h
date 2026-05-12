#ifndef ERROROUTPUT_H
#define ERROROUTPUT_H
#include <exception>
using namespace std;
class NoFile:public exception{
    const char* what() const noexcept override
    {
        return "config file is missing!";
    }
};
class FileEmpty:public exception{
    const char* what() const noexcept override
    {
        return "config file is empty!";
    }
};
class NoFileRequests:public exception
{
    const char* what() const noexcept override
    {
        return "requests file is missing";
    }
};
#endif // ERROROUTPUT_H
