
/***
    * this is IConverter
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
template <typename T,typename U>
class IConverter
{
    private:
    public:
    IConverter()=default;
    virtual U convert(const T & obj)=0;
    ~IConverter()=default;
};

