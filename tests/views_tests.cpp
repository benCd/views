#include "views.hpp"
#include <gtest/gtest.h>
#include <string>

class ViewsTestFixture : public ::testing::Test {
protected:
  class DataProvider
  {
  public:
    void SetInt(int _x) { int_member = _x; }
    int* GetInt() { return &int_member; }
    const int* GetIntConstPtr() { return &int_member; }
    const int& GetIntConstRef() { return int_member; }
    
    void SetDouble(double _x) { double_member = _x; }
    double* GetDouble() { return &double_member; }
    const double* GetDoubleConstPtr() { return &double_member; }
    const double& GetDoubleConstRef() { return double_member; }
    
    void SetString(const std::string& _x) { string_member = _x; }
    std::string* GetString() { return &string_member; }
    const std::string* GetStringConstPtr() { return &string_member; }
    const std::string& GetStringConstRef() { return string_member; }
    
    void SetArrayElement(int index, int value) { 
      if (index >= 0 && index < 10) arr_member[index] = value; 
    }
    int* GetArray() { return arr_member; }
    const int* GetArrayConstPtr() { return arr_member; }
    int& GetArrayElement(int index) { return arr_member[index]; }
    const int& GetArrayElementConstRef(int index) { return arr_member[index]; }

    int* GetNullcheck() { return nullcheck; }
  private:
    int int_member{0};
    double double_member{0.0};
    std::string string_member;
    int arr_member[10] = {1,2,3,4,5,6,7,8,9,10};
    int* nullcheck{nullptr};
  };
  
  class IntPtrView : public view<DataProvider, &DataProvider::GetInt>
  {
  public:
    IntPtrView(DataProvider& from) : view(from) {}
    auto GetInt() { return get(); }
  };

  class DoublePtrView : public view<DataProvider, &DataProvider::GetDouble>
  {
  public:
    DoublePtrView(DataProvider& from) : view(from) {}
    auto GetDouble() { return get(); }
    auto HasDouble() { return has_value(); }
  };

  class IntRefView : public view<DataProvider, &DataProvider::GetIntConstRef>
  {
  public:
    IntRefView(DataProvider& from) : view(from) {}
    auto GetInt() { return get(); }
    auto HasInt() { return has_value(); }
  };

  class DoubleRefView : public view<DataProvider, &DataProvider::GetDoubleConstRef>
  {
  public:
    DoubleRefView(DataProvider& from) : view(from) {}
    auto GetDouble() { return get(); }
    auto HasDouble() { return has_value(); }
  };

  class NullPtrView : public view<DataProvider, &DataProvider::GetNullcheck>
  {
  public:
    NullPtrView(DataProvider& from) : view(from) {}
    auto GetNull() { return get(); }
    auto HasNull() { return has_value(); }
  };


  using multi_view = composite_view<DataProvider, DoublePtrView, IntPtrView>;

  DEFINE_VIEW(StringView, String, DataProvider, GetString)
};

TEST_F(ViewsTestFixture, PtrAccess) {
  DataProvider dp;
  dp.SetInt(10);
  dp.SetDouble(9.9);
  IntPtrView int_view(dp);
  DoublePtrView double_view(dp);
  ASSERT_EQ(int_view.GetInt(), 10);
  ASSERT_EQ(double_view.GetDouble(), 9.9);
}

TEST_F(ViewsTestFixture, RefAccess) {
  DataProvider dp;
  dp.SetInt(10);
  dp.SetDouble(9.9);
  IntRefView int_view(dp);
  DoubleRefView double_view(dp);
  ASSERT_EQ(int_view.GetInt(), 10);
  ASSERT_EQ(double_view.GetDouble(), 9.9);
}

TEST_F(ViewsTestFixture, Nullable) {
  DataProvider dp;
  NullPtrView null_view(dp);
  ASSERT_THROW(null_view.GetNull(), invalid_view_access);
  ASSERT_FALSE(null_view.HasNull());
}

TEST_F(ViewsTestFixture, Composable) {
  DataProvider dp;
  dp.SetInt(10);
  dp.SetDouble(9.9);  
  multi_view mv(dp);
  ASSERT_EQ(mv.GetInt(), 10);
  ASSERT_EQ(mv.GetDouble(), 9.9);
}
