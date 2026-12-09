
/***
    * this is IMemoryFeatcher
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
template <typename T>
class IMemoryFeatcher
{
    private:
    public:
    IMemoryFeatcher()=default;
    virtual T FetchData()=0;
    ~IMemoryFeatcher()=default;
};

