# Set Operations Calculator

تطبيق سطح مكتب مكتوب بـ C++ ومكتبة Qt لإجراء العمليات على المجموعات (Sets) بين مجموعتين من الأعداد الصحيحة.

A Qt/C++ desktop app that performs set operations on two sets of integers.

## المميزات

- **Union** (الاتحاد): \(A \cup B\)
- **Intersection** (التقاطع): \(A \cap B\)
- **A - B** و **B - A** (الفرق)
- **Symmetric Difference** (الفرق التماثلي): \(A \triangle B\)
- **Check Subset**: يتحقق إذا كانت A مجموعة جزئية من B
- **Load Example**: يملأ الحقول بمثال جاهز
- **Clear All**: يمسح كل المدخلات والنتيجة
- يقبل الأرقام مفصولة بفاصلة `,` أو فاصلة منقوطة `;` أو مسافة، ويحذف التكرار تلقائيًا
- يعرض رسالة خطأ لو المدخل مش أرقام صحيحة

## مثال

```
Set A: 1, 2, 3, 4
Set B: 3, 4, 5, 6

Union                = {1, 2, 3, 4, 5, 6}
Intersection         = {3, 4}
A - B                = {1, 2}
B - A                = {5, 6}
Symmetric Difference = {1, 2, 5, 6}
Check Subset         -> A is NOT a Subset of B
```

## هيكل المشروع

```
set-operations-calculator/
├── src/
│   └── main.cpp                  # الكود الكامل للتطبيق
├── docs/
│   └── CODE_EXPLANATION.md       # الكود متقسم 12 جزء مع شرح كل جزء
├── CMakeLists.txt                # البناء باستخدام CMake
├── SetOperationsCalculator.pro   # البناء باستخدام qmake / Qt Creator
└── README.md
```

## المتطلبات

- مترجم C++17 (GCC أو Clang أو MSVC أو MinGW)
- Qt 5 أو Qt 6 (وحدة Widgets)
- CMake 3.16+ (اختياري لو هتستخدم qmake)

## طرق التشغيل

### 1) باستخدام Qt Creator (الأسهل)

1. افتح Qt Creator.
2. `File > Open File or Project` واختار `CMakeLists.txt` أو `SetOperationsCalculator.pro`.
3. اختار الـ Kit المناسب (مثلاً Desktop Qt 6.x MinGW 64-bit).
4. اضغط **Run** (أو `Ctrl + R`).

### 2) باستخدام CMake من سطر الأوامر

```bash
git clone https://github.com/Mohamed-rafat01/set-operations-calculator.git
cd set-operations-calculator
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

ثم شغّل البرنامج:

- Linux / macOS: `./build/SetOperationsCalculator`
- Windows: `build\SetOperationsCalculator.exe` (أو `build\Release\SetOperationsCalculator.exe` مع Visual Studio)

> على Windows لو Qt مش في الـ PATH أضف:
> `-DCMAKE_PREFIX_PATH=C:/Qt/6.x.x/mingw_64`

### 3) باستخدام qmake

```bash
qmake SetOperationsCalculator.pro
make            # على Windows مع MinGW: mingw32-make
./SetOperationsCalculator
```

### تثبيت Qt على Linux (Ubuntu/Debian)

```bash
sudo apt install qt6-base-dev cmake g++
```

## طريقة الاستخدام

1. اكتب عناصر المجموعة A في الحقل الأول، مثل: `1, 2, 3, 4`
2. اكتب عناصر المجموعة B في الحقل الثاني، مثل: `3, 4, 5, 6`
3. اضغط على العملية المطلوبة، والنتيجة هتظهر في خانة **Result**.

## الخوارزميات المستخدمة

البرنامج بيستخدم `std::set<int>` ودوال مكتبة `<algorithm>` القياسية:
`std::set_union`، `std::set_intersection`، `std::set_difference`، `std::set_symmetric_difference`، و`std::includes`.

## شرح الكود

الكود في `src/main.cpp` متقسم 12 جزء، وفوق كل جزء اسمه. شرح كل جزء لوحده موجود في [docs/CODE_EXPLANATION.md](docs/CODE_EXPLANATION.md).
