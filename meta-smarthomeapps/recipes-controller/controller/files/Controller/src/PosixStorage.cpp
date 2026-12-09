/**
    * this is the source for PosixStorage
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "PosixStorage.hpp"
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>
#include <stdexcept>
#include <iostream>
constexpr std::size_t HEADER = sizeof(std::size_t);

/**
    * @breif: map the shared memory into the process address space
    * @param: none
    * @return: void, throws std::runtime_error if mmap fails
*/
void PosixStorage::Map()
{
    ptr_data = mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (ptr_data == MAP_FAILED)
    {
        ptr_data = nullptr;
        close(fd);
        fd = -1;
        std::cout<<"error in mapping memory"<<std::endl;
    }
}

/**
    * @breif: unmap the shared memory and close the descriptor
    * @param: none
    * @return: void
*/
void PosixStorage::Release()
{
    if (ptr_data != nullptr)
    {
        munmap(ptr_data, size);
        ptr_data = nullptr;
    }
    if (fd != -1)
    {
        close(fd);
        fd = -1;
    }
}

/**
    * @breif: constructor with default permissions (0666)
    * @param: name of the shared memory, open flags, size of the region
    * @return: none
*/
PosixStorage::PosixStorage(std::string name, int flags, std::size_t size)
    : PosixStorage(std::move(name), flags, 0666, size)
{
}

/**
    * @breif: constructor, opens, sizes (when O_CREAT) and maps the shared memory
    * @param: name of the shared memory, open flags, permissions, size of the region
    * @return: none, throws std::runtime_error on failure
*/
PosixStorage::PosixStorage(std::string name, int flags, int permissions, std::size_t size)
    : ptr_data(nullptr), fd(-1), flags(flags), permissions(permissions),
      size(size < HEADER + 1 ? HEADER + 1 : size), name(std::move(name))
{
    fd = shm_open(this->name.c_str(), flags, permissions);
    if (fd == -1)
        throw std::runtime_error("PosixStorage: shm_open failed");

    if (flags & O_CREAT)
    {
        if (ftruncate(fd, static_cast<off_t>(this->size)) == -1)
        {
            close(fd);
            fd = -1;
           std::cout<<"error in craeting memory"<<std::endl;
        }
    }

    Map();
}

/**
    * @breif: copy constructor, shares the same shared memory through dup and a new mapping
    * @param: obj the object to copy
    * @return: none
*/
PosixStorage::PosixStorage(const PosixStorage& obj)
    : ptr_data(nullptr), fd(-1), flags(obj.flags), permissions(obj.permissions),
      size(obj.size), name(obj.name)
{
    fd = dup(obj.fd);
    if (fd == -1)
    {
        std::cout<<"Error in creating the memory"<<std::endl;
    } 
    Map();
}

/**
    * @breif: move constructor, takes ownership of the mapping and descriptor
    * @param: obj the object to move from
    * @return: none
*/
PosixStorage::PosixStorage(PosixStorage&& obj) noexcept
    : ptr_data(obj.ptr_data), fd(obj.fd), flags(obj.flags),
      permissions(obj.permissions), size(obj.size), name(std::move(obj.name))
{
    obj.ptr_data = nullptr;
    obj.fd = -1;
}

/**
    * @breif: copy assignment operator
    * @param: obj the object to copy
    * @return: reference to this object
*/
PosixStorage& PosixStorage::operator=(const PosixStorage& obj)
{
    if (this != &obj)
    {
        Release();
        flags = obj.flags;
        permissions = obj.permissions;
        size = obj.size;
        name = obj.name;
        fd = dup(obj.fd);
        if (fd == -1)
        {
            std::cout <<"error in craeting memory"<<std::endl;
        }
        else
        {
            Map();
        } 
    }
    return *this;
}

/**
    * @breif: move assignment operator
    * @param: obj the object to move from
    * @return: reference to this object
*/
PosixStorage& PosixStorage::operator=(PosixStorage&& obj) noexcept
{
    if (this != &obj)
    {
        Release();
        ptr_data = obj.ptr_data;
        fd = obj.fd;
        flags = obj.flags;
        permissions = obj.permissions;
        size = obj.size;
        name = std::move(obj.name);
        obj.ptr_data = nullptr;
        obj.fd = -1;
    }
    return *this;
}

/**
    * @breif: destructor, unmaps and closes (does not shm_unlink)
    * @param: none
    * @return: none
*/
PosixStorage::~PosixStorage()
{
    Release();
}

/**
    * @breif: store the data in the shared memory
    * @param: data to be stored
    * @return: RetStatus::SUCCESS if stored, RetStatus::FAILURE otherwise
*/
RetStatus PosixStorage::Store(const std::string& data)
{
    if (ptr_data == nullptr || data.size() > size - HEADER)
        return RetStatus::FAILURE;

    char* base = static_cast<char*>(ptr_data);
    std::memcpy(base + HEADER, data.data(), data.size());
    std::size_t len = data.size();
    std::memcpy(base, &len, HEADER);
    return RetStatus::SUCCESS;
}

/**
    * @breif: get the data from the shared memory
    * @param: data reference that receives the stored data
    * @return: RetStatus::SUCCESS if read, RetStatus::FAILURE otherwise
*/
RetStatus PosixStorage::Get(std::string& data)
{
    if (ptr_data == nullptr)
        return RetStatus::FAILURE;

    const char* base = static_cast<const char*>(ptr_data);
    std::size_t len = 0;
    std::memcpy(&len, base, HEADER);

    if (len > size - HEADER)
        return RetStatus::FAILURE;

    data.assign(base + HEADER, len);
    return RetStatus::SUCCESS;
}