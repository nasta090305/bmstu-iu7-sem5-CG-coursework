#pragma once

#include <memory>
#include <unordered_map>

template<typename Type>
class BaseDispatcher
{
    /*template <typename Concrete_T, int cmp_id>
    friend IMetaObject<Concrete_T, cmp_id>::IMetaObject();*/
    using FactoryPtr = std::shared_ptr<Type>(*)();
public:
    static std::shared_ptr<Type> dispatch(int id) { return static_map[id](); };
    //FIXME:
    constexpr static bool add_to_map(int id, FactoryPtr obj) {
        return static_map.emplace(id, obj).second;
    };
private:
    static inline std::unordered_map<int, FactoryPtr> static_map;
};

template <typename Type, int object_id>
class IMetaObject
{
public:
    IMetaObject() = default;
    virtual ~IMetaObject() = default;

    constexpr static inline int _compile_time_id = object_id;
    constexpr int get_compile_time_id() const noexcept { return _compile_time_id; }
    static std::shared_ptr<Type> Instance() { return std::make_shared<Type>(); }
};

template<typename Base, typename Derived, int id>
class IMetaFactory
    : virtual public Base
    , public IMetaObject<Derived, id>
{
public:
    using IMetaObject<Derived, id>::_compile_time_id;
    IMetaFactory() = default;
    virtual ~IMetaFactory() = default;
private:
    static std::shared_ptr<Base> create() { return std::make_shared<Derived>(); }
private:
    static inline const bool _add_to_map = BaseDispatcher<Base>::add_to_map(id, &IMetaFactory<Base, Derived, id>::create);
};
