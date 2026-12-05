// =====================================================================
//  Set Operations Calculator (Qt / C++)
// =====================================================================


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


// =====================================================================
//  PART 2: CLASS DEFINITION & MEMBER VARIABLES (تعريف الكلاس والمتغيرات)
// =====================================================================
class SetCalculator : public QWidget {
private:
    QLineEdit *inputA, *inputB;
    QTextEdit *result;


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


        // =============================================================
        //  PART 10: RESULT AREA (خانة النتيجة)
        // =============================================================
        mainLayout->addWidget(new QLabel("Result:"));

        result = new QTextEdit;
        result->setReadOnly(true);
        result->setPlaceholderText("Operation result will appear here...");
        mainLayout->addWidget(result);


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


// =====================================================================
//  PART 12: MAIN FUNCTION (الدالة الرئيسية)
// =====================================================================
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    SetCalculator window;
    window.show();

    return app.exec();
}
