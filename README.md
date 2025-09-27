# Views

A simple C++ header-only library to detangle dependency messes and dealing with bulky objects. Share only what you want.

## What it does

Provides an interface to extract individual members from complex objects, allowing for abstraction and not having to pass an entire object around.

```cpp
#include "views.hpp"

class DataProvider {
public:
    int* GetValue() { return &value; }
    std::string* GetName() { return &name; }
private:
    int value = 42;
    std::string name = "test";
};

// Define individual views
DEFINE_VIEW(ValueView, Value, DataProvider, GetValue)
DEFINE_VIEW(NameView, Name, DataProvider, GetName)

// Basic usage
DataProvider provider;
ValueView value_view(provider);

if (value_view.HasValue()) {
    auto val = value_view.GetValue();
    std::cout << val << std::endl;
}

// Composite view - combine multiple views
composite_view<DataProvider, ValueView, NameView> combined(provider);
if (combined.HasValue()) {
    auto val = combined.GetValue();
    auto name = combined.GetName();
}
```

## Building

Requires C++17. Uses CMake:

```bash
mkdir build && cd build
cmake ..
make
```

Run tests with `ctest` or `./views_tests`.
