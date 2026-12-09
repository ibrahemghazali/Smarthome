/***
    * this is PosixStorage
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include <string>
#include <cstddef>
#include "IStorage.hpp"
#include "common.hpp"

class PosixStorage : public IStorage<std::string>
{
private:
    void*       ptr_data;
    int         fd;
    int         flags;
    int         permissions;
    std::size_t size;
    std::string name;

    void Map();
    void Release();

    static constexpr std::size_t DEFAULT_SIZE = 4096;
    public:

    PosixStorage(std::string name, int flags, std::size_t size = DEFAULT_SIZE);
    PosixStorage(std::string name, int flags, int permissions, std::size_t size = DEFAULT_SIZE);
    PosixStorage(const PosixStorage& obj);
    PosixStorage(PosixStorage&& obj) noexcept;
    PosixStorage& operator=(const PosixStorage& obj);
    PosixStorage& operator=(PosixStorage&& obj) noexcept;

    virtual RetStatus Store(const std::string& data) override;
    virtual RetStatus Get(std::string& data) override;

    virtual ~PosixStorage();
};