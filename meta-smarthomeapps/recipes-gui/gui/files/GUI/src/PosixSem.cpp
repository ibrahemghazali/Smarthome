/**
    * this is the source for PosixSem
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "PosixSem.hpp"
#include <fcntl.h>
#include <cerrno>
#include <ctime>
#include <stdexcept>

/**
    * @breif: open an existing named semaphore
    * @param: string name: the name of the semaphore
    * @param: int flags: the flags for the semaphore
    * @return: RetStatus::SUCCESS if opened, RetStatus::FAILURE otherwise
*/
RetStatus PosixSem::open(std::string name,int flags)
{
    this->sem=sem_open(name.c_str(),flags);
    if(this->sem==SEM_FAILED)
    {
        return RetStatus::FAILURE;
    }
    return RetStatus::SUCCESS;
}

/**
    * @breif: open or create a named semaphore
    * @param: string name: the name of the semaphore
    * @param: int flags: the flags for the semaphore
    * @param: int mode: the permissions for the semaphore
    * @param: int value: the initial value for the semaphore
    * @return: RetStatus::SUCCESS if opened, RetStatus::FAILURE otherwise
*/
RetStatus PosixSem::open(std::string name,int flags,int mode,int value)
{
    this->sem=sem_open(name.c_str(),flags,static_cast<mode_t>(mode),static_cast<unsigned int>(value));
    if(this->sem==SEM_FAILED)
    {
        return RetStatus::FAILURE;
    }
    return RetStatus::SUCCESS;
}

/**
    * @breif: close the semaphore (does not remove its name from the system)
    * @param: none
    * @return: RetStatus::SUCCESS if closed, RetStatus::FAILURE otherwise
*/
RetStatus PosixSem::close()
{
    if(this->sem==SEM_FAILED||this->sem==nullptr)
    {
        return RetStatus::FAILURE;
    }

    int ret=sem_close(this->sem);
    this->sem=SEM_FAILED;

    if(-1==ret)
    {
        return RetStatus::FAILURE;
    }
    return RetStatus::SUCCESS;
}

/**
    * @breif: constructor for PosixSem, opens an existing semaphore
    * @param: string name: the name of the semaphore
    * @param: int flags: the flags for the semaphore
    * @return: none, throws std::runtime_error if the open fails
*/
PosixSem::PosixSem(std::string name,int flags)
{
    if(RetStatus::SUCCESS!=this->open(name,flags))
    {
        throw std::runtime_error("PosixSem: failed to open semaphore");
    }
    this->name=name;
    this->flags=flags;
}

/**
    * @breif: constructor for PosixSem, opens or creates a semaphore
    * @param: string name: the name of the semaphore
    * @param: int flags: the flags for the semaphore
    * @param: int mode: the permissions for the semaphore
    * @param: int value: the initial value for the semaphore
    * @return: none, throws std::runtime_error if the open fails
*/
PosixSem::PosixSem(std::string name,int flags,int mode,int value)
{
    if(RetStatus::SUCCESS!=this->open(name,flags,mode,value))
    {
        throw std::runtime_error("PosixSem: failed to open semaphore");
    }
    this->name=name;
    this->flags=flags;
    this->modes=mode;
    this->value=value;
}

/**
    * @breif: copy constructor for PosixSem, opens the same named semaphore again
    * @param: obj the object to copy
    * @return: none, throws std::runtime_error if the open fails
*/
PosixSem::PosixSem(const PosixSem & obj)
{
    if(RetStatus::SUCCESS!=this->open(obj.name,0))
    {
        throw std::runtime_error("PosixSem: failed to copy semaphore");
    }
    this->name=obj.name;
    this->flags=obj.flags;
    this->modes=obj.modes;
    this->value=obj.value;
}

/**
    * @breif: move constructor for PosixSem, takes ownership of the semaphore
    * @param: obj the object to move from
    * @return: none
*/
PosixSem::PosixSem(PosixSem && obj) noexcept
    : sem(obj.sem), name(std::move(obj.name)), flags(obj.flags),
      modes(obj.modes), value(obj.value)
{
    obj.sem=SEM_FAILED;
}

/**
    * @breif: copy assignment operator for PosixSem
    * @param: obj the object to copy
    * @return: reference to this object
*/
PosixSem& PosixSem::operator=(const PosixSem & obj)
{
    if(this!=&obj)
    {
        this->close();
        if(RetStatus::SUCCESS!=this->open(obj.name,0))
        {
            throw std::runtime_error("PosixSem: failed to copy semaphore");
        }
        this->name=obj.name;
        this->flags=obj.flags;
        this->modes=obj.modes;
        this->value=obj.value;
    }
    return *this;
}

/**
    * @breif: move assignment operator for PosixSem
    * @param: obj the object to move from
    * @return: reference to this object
*/
PosixSem& PosixSem::operator=(PosixSem && obj) noexcept
{
    if(this!=&obj)
    {
        this->close();
        this->sem=obj.sem;
        this->name=std::move(obj.name);
        this->flags=obj.flags;
        this->modes=obj.modes;
        this->value=obj.value;
        obj.sem=SEM_FAILED;
    }
    return *this;
}

/**
    * @breif: wait on the semaphore, blocks while the value is 0, retries when interrupted by a signal
    * @param: none
    * @return: RetStatus::SUCCESS if acquired, RetStatus::FAILURE otherwise
*/
RetStatus PosixSem::Wait()
{
    if(this->sem==SEM_FAILED)
    {
        return RetStatus::FAILURE;
    }

    int ret;
    do
    {
        ret=sem_wait(this->sem);
    } while(-1==ret&&EINTR==errno);

    if(-1==ret)
    {
        return RetStatus::FAILURE;
    }
    return RetStatus::SUCCESS;
}

/**
    * @breif: try to wait on the semaphore without blocking
    * @param: none
    * @return: RetStatus::SUCCESS if acquired, RetStatus::FAILURE if the value is 0 or on error
*/
RetStatus PosixSem::TryWait()
{
    if(this->sem==SEM_FAILED)
    {
        return RetStatus::FAILURE;
    }

    int ret;
    do
    {
        ret=sem_trywait(this->sem);
    } while(-1==ret&&EINTR==errno);

    if(-1==ret)
    {
        return RetStatus::FAILURE;
    }
    return RetStatus::SUCCESS;
}

/**
    * @breif: wait on the semaphore with a timeout
    * @param: int milliseconds: the maximum time to wait
    * @return: RetStatus::SUCCESS if acquired, RetStatus::FAILURE on timeout or error
*/
RetStatus PosixSem::TimedWait(int milliseconds)
{
    if(this->sem==SEM_FAILED)
    {
        return RetStatus::FAILURE;
    }

    timespec ts{};
    clock_gettime(CLOCK_REALTIME,&ts);
    ts.tv_sec+=milliseconds/1000;
    ts.tv_nsec+=static_cast<long>(milliseconds%1000)*1000000L;
    if(ts.tv_nsec>=1000000000L)
    {
        ts.tv_sec+=1;
        ts.tv_nsec-=1000000000L;
    }

    int ret;
    do
    {
        ret=sem_timedwait(this->sem,&ts);
    } while(-1==ret&&EINTR==errno);

    if(-1==ret)
    {
        return RetStatus::FAILURE;
    }
    return RetStatus::SUCCESS;
}

/**
    * @breif: signal the semaphore, increments the value and wakes one waiter
    * @param: none
    * @return: RetStatus::SUCCESS if posted, RetStatus::FAILURE otherwise
*/
RetStatus PosixSem::Post()
{
    if(this->sem==SEM_FAILED)
    {
        return RetStatus::FAILURE;
    }

    if(-1==sem_post(this->sem))
    {
        return RetStatus::FAILURE;
    }
    return RetStatus::SUCCESS;
}

/**
    * @breif: get the current value of the semaphore (for debugging only, it can change immediately)
    * @param: int & value: receives the value of the semaphore
    * @return: RetStatus::SUCCESS if read, RetStatus::FAILURE otherwise
*/
RetStatus PosixSem::getValue(int & value)
{
    if(this->sem==SEM_FAILED)
    {
        return RetStatus::FAILURE;
    }

    if(-1==sem_getvalue(this->sem,&value))
    {
        return RetStatus::FAILURE;
    }
    return RetStatus::SUCCESS;
}

/**
    * @breif: remove the semaphore name from the system, call once from the owner
    * @param: none
    * @return: RetStatus::SUCCESS if unlinked, RetStatus::FAILURE otherwise
*/
RetStatus PosixSem::Unlink()
{
    if(this->name.empty())
    {
        return RetStatus::FAILURE;
    }

    if(-1==sem_unlink(this->name.c_str()))
    {
        return RetStatus::FAILURE;
    }
    return RetStatus::SUCCESS;
}

/**
    * @breif: destructor for PosixSem, closes only (does not unlink)
    * @param: none
    * @return: none
*/
PosixSem::~PosixSem()
{
    this->close();
}