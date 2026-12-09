
/***
    * this is MemoryFeatcher
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "nlohmann/json.hpp"
#include "IStorage.hpp"
#include "IMemoryFeatcher.hpp"
#include "PosixSem.hpp"
class MemoryFeatcher :public IMemoryFeatcher<nlohmann::json>
{
    private:
    std::unique_ptr<IStorage<std::string>> storage;
    std::unique_ptr<PosixSem> sem;
    public:
    MemoryFeatcher(std::unique_ptr<IStorage<std::string>> storage,std::unique_ptr<PosixSem> sem)
    :storage(std::move(storage)),sem(std::move(sem))
    {
    }
    virtual nlohmann::json FetchData() override;
    ~MemoryFeatcher()=default;
};

