/***
    * this is PosixSem
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include <string>
#include <semaphore.h>
#include "common.hpp"

class PosixSem
{
    private:
    sem_t*      sem     = SEM_FAILED;
    std::string name;
    int         flags   = 0;
    int         modes   = 0;
    int         value   = 0;

    public:
    RetStatus open(std::string name,int flags);
    RetStatus open(std::string name,int flags,int mode,int value);
    RetStatus close();
    PosixSem(std::string name,int flags);
    PosixSem(std::string name,int flags,int mode,int value);
    PosixSem(const PosixSem & obj);
    PosixSem(PosixSem && obj) noexcept;
    PosixSem& operator=(const PosixSem & obj);
    PosixSem& operator=(PosixSem && obj) noexcept;
    RetStatus Wait();
    RetStatus TryWait();
    RetStatus TimedWait(int milliseconds);
    RetStatus Post();
    RetStatus getValue(int & value);
    RetStatus Unlink();
    ~PosixSem();
};