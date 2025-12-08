#pragma once
#include <exception>
#include <string>

class BaseException : public std::exception
{
public:
    explicit BaseException(const char *msg) : _msg(msg) { }

    const char *what() const noexcept override { return "Error"; }

protected:
    const char *_msg;
};

class SourceException : public BaseException
{
public:
    explicit SourceException(const char *msg) : BaseException(msg) { }

    const char *what() const noexcept override { return "Load error"; }
};


class ModelException : public BaseException
{
public:
    explicit ModelException(const char *msg) : BaseException(msg) { }

    const char *what() const noexcept override { return "Model error"; }
};


class CameraException : public BaseException
{
public:
    explicit CameraException(const char *msg) : BaseException(msg) { }

    const char *what() const noexcept override { return "Camera error"; }
};

class MathException : public BaseException
{
public:
    explicit MathException(const char *msg) : BaseException(msg) { }

    const char *what() const noexcept override { return "Math domain error"; }
};


class IteratorException : public BaseException
{
public:
    IteratorException(
        const char *filename,
        const char *classname,
        long long time,
        const char *info = "Invalid iterator error!\n") :
        BaseException(filename) {};
};
