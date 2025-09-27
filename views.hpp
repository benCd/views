#pragma once

#include <type_traits>
#include <exception>
#include <functional>

template <class Klass, class R, class... Args>
auto mem_func_ptr_type(R (Klass::*)(Args...));


class invalid_view_access : public std::exception
{
};

template <class Klass, auto Getter>
class view
{
public:
  using return_type = std::invoke_result_t<decltype(Getter), Klass>;
  using value_type = std::decay_t<std::remove_pointer_t<std::remove_cv_t<return_type>>>;
  static_assert(std::is_pointer_v<return_type> || std::is_reference_v<return_type>, "Invalid getter");

  view() = delete;
  view(view&) = default;
  view(view&&) = default;
  
  view(const Klass& from) : m_value([&from]() {
    if constexpr (std::is_pointer_v<return_type>) {
      return std::invoke(Getter, from);
    } else {
      return &std::invoke(Getter, from);
    }
  }())
  {
  }
  
protected:
  bool has_value() const { return m_value; }
  const value_type& get() const
  {
    if (!has_value())
      throw(invalid_view_access());
    return *m_value;
  }
private:
  const value_type* m_value{nullptr};
};

template <class Klass, class... View>
class composite_view : public View...
{
 public:
  composite_view(Klass& from) : View(from)... {}
};

#define VIEW_PTR_TO_MEMBER(KLASS, ACCESSOR) &KLASS::ACCESSOR
#define VIEW_CONSTRUCTOR(NAME, KLASS) NAME ( KLASS& from ) : view(from) {}
#define VIEW_GETTER(PROP_NAME)                                                 \
  auto Get##PROP_NAME() { return get(); }
#define VIEW_HAS(PROP_NAME)                                      \
  auto Has##PROP_NAME() { return has_value(); }

#define DEFINE_VIEW(NAME, PROP_NAME, KLASS, ACCESSOR)                          \
  class NAME : public view<KLASS, VIEW_PTR_TO_MEMBER(KLASS, ACCESSOR)> {       \
  public:                                                                      \
    VIEW_CONSTRUCTOR(NAME, KLASS)                                              \
    VIEW_GETTER(PROP_NAME)                                                     \
    VIEW_HAS(PROP_NAME)                                                        \
  private:                                                                     \
    using view::has_value;                                                     \
    using view::get;                                                           \
  };
