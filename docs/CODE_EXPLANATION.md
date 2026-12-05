# شرح كود Set Operations Calculator

الكود الكامل موجود في `src/main.cpp` ومقسم 12 جزء، وفوق كل جزء تعليق باسمه. الملف ده بيعرض كل جزء لوحده وتحته شرحه.

## فهرس الأجزاء

- PART 1: LIBRARIES (المكتبات)
- PART 2: CLASS DEFINITION & MEMBER VARIABLES (تعريف الكلاس والمتغيرات)
- PART 3: READ INPUT -> SET (قراءة المدخلات وتحويلها لمجموعة)
- PART 4: DISPLAY SET (عرض المجموعة بشكل {1, 2, 3})
- PART 5: SET OPERATIONS (عمليات المجموعات)
- PART 6: CHECK SUBSET (التحقق من المجموعة الجزئية)
- PART 7: WINDOW, TITLE & INPUT FIELDS (النافذة والعنوان وحقول الإدخال)
- PART 8: OPERATION BUTTONS (أزرار العمليات)
- PART 9: EXTRA BUTTONS: SUBSET / EXAMPLE / CLEAR (الأزرار الإضافية)
- PART 10: RESULT AREA (خانة النتيجة)
- PART 11: STYLING (التنسيق والألوان)
- PART 12: MAIN FUNCTION (الدالة الرئيسية)

---

## PART 1: LIBRARIES (المكتبات)

```cpp
// =====================================================================
//  PART 1: LIBRARIES (المكتبات)
// =====================================================================
#include <QApplication>
#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QMessageBox>
#include <QRegularExpression>

#include <set>
#include <algorithm>
#include <iterator>

using namespace std;
```

### الشرح

الجزء ده بيضيف المكتبات اللي البرنامج محتاجها.

- **مكتبات Qt:** `QApplication` لتشغيل البرنامج، و`QWidget` للنافذة، و`QLineEdit` لحقول الإدخال، و`QPushButton` للأزرار، و`QTextEdit` لخانة النتيجة، و`QVBoxLayout` و`QGridLayout` لترتيب العناصر، و`QLabel` للنصوص، و`QMessageBox` لرسائل الخطأ، و`QRegularExpression` لتقسيم النص.
- **مكتبات C++ القياسية:** `<set>` للمجموعات، و`<algorithm>` لدوال العمليات (`set_union` وغيرها)، و`<iterator>` علشان `inserter`.
- `using namespace std;` علشان نكتب `set` بدل `std::set`.

---

## PART 2: CLASS DEFINITION & MEMBER VARIABLES (تعريف الكلاس والمتغيرات)

```cpp
// =====================================================================
//  PART 2: CLASS DEFINITION & MEMBER VARIABLES (تعريف الكلاس والمتغيرات)
// =====================================================================
class SetCalculator : public QWidget {
private:
    QLineEdit *inputA, *inputB;
    QTextEdit *result;
```

### الشرح

هنا بنعرّف الكلاس `SetCalculator`، وهو بيورث من `QWidget`، يعني الكلاس نفسه هو نافذة البرنامج.

المتغيرات الخاصة (private):

- `inputA` و`inputB`: حقلين الإدخال للمجموعة A والمجموعة B.
- `result`: الخانة اللي بتظهر فيها النتيجة.

بنعرّفهم كمؤشرات (`*`) لأن Qt بيعمل العناصر بـ `new`، وبيمسحها تلقائيًا لما النافذة تتقفل.

---

## PART 3: READ INPUT -> SET (قراءة المدخلات وتحويلها لمجموعة)

```cpp
// =================================================================
//  PART 3: READ INPUT -> SET (قراءة المدخلات وتحويلها لمجموعة)
// =================================================================
bool readSet(QString text, set<int>& s) {
    s.clear();

    QStringList values = text.split(
        QRegularExpression("[,;\\s]+"),
        Qt::SkipEmptyParts
    );

    for (QString value : values) {
        bool ok;
        int number = value.toInt(&ok);

        if (!ok)
            return false;

        s.insert(number);
    }

    return true;
}
```

### الشرح

الدالة `readSet` بتاخد النص اللي المستخدم كتبه، وبتحوّله لمجموعة أرقام `set<int>`.

1. `s.clear()`: بتفضي المجموعة الأول.
2. `text.split(...)`: بتقسم النص باستخدام Regular Expression `[,;\\s]+`، يعني أي فاصلة أو فاصلة منقوطة أو مسافة (أو أكتر من واحدة ورا بعض).
3. `Qt::SkipEmptyParts`: بتتجاهل الأجزاء الفاضية.
4. لكل جزء: `toInt(&ok)` بتحاول تحوّله لرقم. لو فشلت (`ok = false`) الدالة بترجع `false`.
5. `s.insert(number)`: بتضيف الرقم للمجموعة. `set` بيشيل التكرار تلقائيًا وبيرتب الأرقام تصاعديًا.

مثال: `"3, 1; 2 2"` بتتحول لـ `{1, 2, 3}`.

---

## PART 4: DISPLAY SET (عرض المجموعة بشكل {1, 2, 3})

```cpp
// =================================================================
//  PART 4: DISPLAY SET (عرض المجموعة بشكل {1, 2, 3})
// =================================================================
QString displaySet(set<int> s) {
    QString output = "{";
    bool first = true;

    for (int x : s) {
        if (!first)
            output += ", ";

        output += QString::number(x);
        first = false;
    }

    return output + "}";
}
```

### الشرح

الدالة `displaySet` بتحوّل المجموعة لنص مقروء زي `{1, 2, 3}`.

- بتبدأ بـ `{`.
- المتغير `first` بيمنع إضافة فاصلة قبل أول رقم.
- `QString::number(x)` بتحوّل الرقم لنص.
- في الآخر بتضيف `}`.

لو المجموعة فاضية النتيجة بتبقى `{}`.

---

## PART 5: SET OPERATIONS (عمليات المجموعات)

```cpp
// =================================================================
//  PART 5: SET OPERATIONS (عمليات المجموعات)
// =================================================================
void calculate(QString op) {
    set<int> A, B, R;

    if (!readSet(inputA->text(), A) ||
        !readSet(inputB->text(), B)) {
        QMessageBox::warning(
            this, "Invalid Input",
            "Please enter valid integer values."
        );
        return;
    }

    if (op == "Union")
        set_union(A.begin(), A.end(), B.begin(), B.end(),
                  inserter(R, R.begin()));

    else if (op == "Intersection")
        set_intersection(A.begin(), A.end(), B.begin(), B.end(),
                         inserter(R, R.begin()));

    else if (op == "A - B")
        set_difference(A.begin(), A.end(), B.begin(), B.end(),
                       inserter(R, R.begin()));

    else if (op == "B - A")
        set_difference(B.begin(), B.end(), A.begin(), A.end(),
                       inserter(R, R.begin()));

    else if (op == "Symmetric Difference")
        set_symmetric_difference(
            A.begin(), A.end(),
            B.begin(), B.end(),
            inserter(R, R.begin())
        );

    result->setText(
        op + " = " + displaySet(R)
    );
}
```

### الشرح

الدالة `calculate` هي قلب البرنامج، وبتنفّذ العملية اللي اسمها في `op`.

1. بتعمل 3 مجموعات: `A` و`B` والنتيجة `R`.
2. بتقرأ الحقلين بـ `readSet`. لو أي واحد فيهم غلط بتظهر رسالة خطأ بـ `QMessageBox::warning` وبتوقف.
3. بتختار العملية حسب اسم الزرار:

| العملية | الدالة | المعنى |
|---|---|---|
| Union | `set_union` | كل العناصر اللي في A أو B |
| Intersection | `set_intersection` | العناصر المشتركة بس |
| A - B | `set_difference(A, B)` | اللي في A ومش في B |
| B - A | `set_difference(B, A)` | اللي في B ومش في A |
| Symmetric Difference | `set_symmetric_difference` | اللي في واحدة بس من الاتنين |

4. `inserter(R, R.begin())` بيخلّي الدالة تضيف النتايج جوه `R`.
5. في الآخر بتعرض النتيجة بالشكل: `Union = {1, 2, 3, 4, 5, 6}`.

الدوال دي شغالة لأن `set` دايمًا مترتب، وده شرط في دوال `<algorithm>` دي.

---

## PART 6: CHECK SUBSET (التحقق من المجموعة الجزئية)

```cpp
    // =================================================================
    //  PART 6: CHECK SUBSET (التحقق من المجموعة الجزئية)
    // =================================================================
    void checkSubset() {
        set<int> A, B;

        if (!readSet(inputA->text(), A) ||
            !readSet(inputB->text(), B)) {
            QMessageBox::warning(
                this, "Invalid Input",
                "Please enter valid integer values."
            );
            return;
        }

        bool answer = includes(
            B.begin(), B.end(),
            A.begin(), A.end()
        );

        result->setText(
            answer ? "A is a Subset of B"
                   : "A is NOT a Subset of B"
        );
    }

public:
    SetCalculator() {
```

### الشرح

الدالة `checkSubset` بتشوف هل A مجموعة جزئية من B، يعني هل كل عنصر في A موجود في B.

- بتقرأ المجموعتين بنفس طريقة الجزء اللي قبله.
- `includes(B..., A...)` بترجع `true` لو B فيها كل عناصر A.
- بتعرض `A is a Subset of B` أو `A is NOT a Subset of B`.

ملاحظة: المجموعة الفاضية دايمًا مجموعة جزئية من أي مجموعة.

---

## PART 7: WINDOW, TITLE & INPUT FIELDS (النافذة والعنوان وحقول الإدخال)

```cpp
// =============================================================
//  PART 7: WINDOW, TITLE & INPUT FIELDS (النافذة والعنوان وحقول الإدخال)
// =============================================================
setWindowTitle("Set Operations Calculator");
resize(650, 520);

QVBoxLayout *mainLayout = new QVBoxLayout(this);

QLabel *title = new QLabel("SET OPERATIONS CALCULATOR");
title->setAlignment(Qt::AlignCenter);
title->setStyleSheet(
    "font-size: 24px; font-weight: bold; color: #55aaff;"
);

mainLayout->addWidget(title);

mainLayout->addWidget(new QLabel("Enter Set A:"));
inputA = new QLineEdit;
inputA->setPlaceholderText("Example: 1, 2, 3, 4");
mainLayout->addWidget(inputA);

mainLayout->addWidget(new QLabel("Enter Set B:"));
inputB = new QLineEdit;
inputB->setPlaceholderText("Example: 3, 4, 5, 6");
mainLayout->addWidget(inputB);
```

### الشرح

ده أول جزء في الـ Constructor (الدالة اللي بتشتغل أول ما النافذة تتعمل).

- `setWindowTitle` و`resize`: عنوان النافذة وحجمها (650×520).
- `QVBoxLayout`: ترتيب رأسي، العناصر بتتحط تحت بعض.
- العنوان `SET OPERATIONS CALCULATOR`: في النص (`AlignCenter`)، وبخط كبير وعريض ولون أزرق.
- لكل مجموعة: `QLabel` فيه اسمها، و`QLineEdit` للإدخال، و`setPlaceholderText` بيكتب مثال باهت جوه الحقل.

---

## PART 8: OPERATION BUTTONS (أزرار العمليات)

```cpp
// =============================================================
//  PART 8: OPERATION BUTTONS (أزرار العمليات)
// =============================================================
QGridLayout *grid = new QGridLayout;

QStringList operations = {
    "Union",
    "Intersection",
    "A - B",
    "B - A",
    "Symmetric Difference"
};

int row = 0, col = 0;

for (QString op : operations) {
    QPushButton *btn = new QPushButton(op);
    grid->addWidget(btn, row, col);

    connect(btn, &QPushButton::clicked,
            this, [this, op]() {
        calculate(op);
    });

    col++;
    if (col == 2) {
        col = 0;
        row++;
    }
}
```

### الشرح

هنا بنعمل أزرار العمليات الخمسة.

- `QGridLayout`: ترتيب على شكل جدول (صفوف وأعمدة).
- `operations`: قائمة بأسماء العمليات.
- الحلقة `for` بتعمل زرار لكل عملية، وبتحطه في `(row, col)`.
- `connect(...)`: بتربط ضغطة الزرار بدالة. الـ lambda `[this, op]` بتنادي `calculate(op)` باسم العملية.
- `col` و`row`: كل صف فيه زرارين. لما `col` يوصل 2 بيرجع 0 والصف بيزيد.

الترتيب النهائي:

| | عمود 0 | عمود 1 |
|---|---|---|
| صف 0 | Union | Intersection |
| صف 1 | A - B | B - A |
| صف 2 | Symmetric Difference | (Check Subset) |

---

## PART 9: EXTRA BUTTONS: SUBSET / EXAMPLE / CLEAR (الأزرار الإضافية)

```cpp
// =============================================================
//  PART 9: EXTRA BUTTONS: SUBSET / EXAMPLE / CLEAR (الأزرار الإضافية)
// =============================================================
QPushButton *subsetBtn = new QPushButton("Check Subset");
grid->addWidget(subsetBtn, row, 1);

connect(subsetBtn, &QPushButton::clicked,
        this, [this]() { checkSubset(); });

QPushButton *exampleBtn = new QPushButton("Load Example");
grid->addWidget(exampleBtn, row + 1, 0);

connect(exampleBtn, &QPushButton::clicked, this, [this]() {
    inputA->setText("1, 2, 3, 4");
    inputB->setText("3, 4, 5, 6");
});

QPushButton *clearBtn = new QPushButton("Clear All");
grid->addWidget(clearBtn, row + 1, 1);

connect(clearBtn, &QPushButton::clicked, this, [this]() {
    inputA->clear();
    inputB->clear();
    result->clear();
});

mainLayout->addLayout(grid);
```

### الشرح

الأزرار الإضافية:

- **Check Subset:** بيتحط في `(row, 1)`، يعني جنب Symmetric Difference، وبينادي `checkSubset()`.
- **Load Example:** في `(row + 1, 0)`، وبيكتب `1, 2, 3, 4` في A و`3, 4, 5, 6` في B.
- **Clear All:** في `(row + 1, 1)`، وبيمسح الحقلين وخانة النتيجة.

في الآخر `mainLayout->addLayout(grid)` بتضيف الجدول كله للنافذة.

ملاحظة: في النسخة الأصلية زرار Check Subset كان بيتحط في `(row, 0)`، فوق زرار Symmetric Difference بالظبط. علشان كده اتنقل للعمود 1.

---

## PART 10: RESULT AREA (خانة النتيجة)

```cpp
// =============================================================
//  PART 10: RESULT AREA (خانة النتيجة)
// =============================================================
mainLayout->addWidget(new QLabel("Result:"));

result = new QTextEdit;
result->setReadOnly(true);
result->setPlaceholderText("Operation result will appear here...");
mainLayout->addWidget(result);
```

### الشرح

خانة النتيجة:

- `QLabel("Result:")`: عنوان الخانة.
- `QTextEdit`: مربع نص كبير.
- `setReadOnly(true)`: المستخدم يقدر يقرأ وينسخ بس، مش يكتب.
- `setPlaceholderText`: نص باهت بيظهر لما الخانة تكون فاضية.

---

## PART 11: STYLING (التنسيق والألوان)

```cpp
        // =============================================================
        //  PART 11: STYLING (التنسيق والألوان)
        // =============================================================
        setStyleSheet(
            "QWidget { background-color: #101827; color: white; }"
            "QLineEdit, QTextEdit {"
            "background-color: #1e293b;"
            "color: white;"
            "padding: 10px;"
            "border: 1px solid #334155;"
            "border-radius: 6px;"
            "}"
            "QPushButton {"
            "background-color: #2563eb;"
            "color: white;"
            "padding: 10px;"
            "border-radius: 6px;"
            "font-weight: bold;"
            "}"
            "QPushButton:hover { background-color: #1d4ed8; }"
            "QLabel { font-size: 14px; }"
        );
    }
};
```

### الشرح

التنسيق بـ Qt Style Sheets، وهي شبه CSS:

| العنصر | التنسيق |
|---|---|
| `QWidget` | خلفية كحلي غامق `#101827` وكتابة بيضا |
| `QLineEdit` و`QTextEdit` | خلفية `#1e293b`، وحدود رمادي، وحواف مدورة |
| `QPushButton` | أزرق `#2563eb`، وخط عريض، وحواف مدورة |
| `QPushButton:hover` | أزرق أغمق `#1d4ed8` لما الماوس يقف عليه |
| `QLabel` | حجم خط 14px |

---

## PART 12: MAIN FUNCTION (الدالة الرئيسية)

```cpp
// =====================================================================
//  PART 12: MAIN FUNCTION (الدالة الرئيسية)
// =====================================================================
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    SetCalculator window;
    window.show();

    return app.exec();
}
```

### الشرح

الدالة `main` هي نقطة بداية البرنامج.

1. `QApplication app(argc, argv)`: بتجهّز تطبيق Qt، ولازم تتعمل قبل أي نافذة.
2. `SetCalculator window`: بتعمل النافذة (وده بيشغّل الـ Constructor اللي فيه الأجزاء من 7 لـ 11).
3. `window.show()`: بتعرض النافذة.
4. `app.exec()`: بتشغّل حلقة الأحداث (Event Loop)، اللي بتستنى ضغطات الأزرار والكتابة لحد ما النافذة تتقفل.
