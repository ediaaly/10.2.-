#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
using namespace std;

enum Spec { KN, IN, ME, FI, TN };

struct Student
{
    string prizv;
    int kurs;
    Spec spec;
    int physics;
    int math;

    union
    {
        int programming;
        int numerical;
        int pedagogy;
    };
};

// Введення даних
void Create(Student* p, int N)
{
    int s;

    for (int i = 0; i < N; i++)
    {
        cout << "\nStudent " << i + 1 << endl;

        cout << "Surname: ";
        cin >> p[i].prizv;

        cout << "Course: ";
        cin >> p[i].kurs;

        cout << "0-KN, 1-IN, 2-ME, 3-FI, 4-TN: ";

        do
        {
            cin >> s;
        } while (s < 0 || s > 4);

        p[i].spec = (Spec)s;

        cout << "Physics: ";
        cin >> p[i].physics;

        cout << "Math: ";
        cin >> p[i].math;

        if (p[i].spec == KN)
        {
            cout << "Programming: ";
            cin >> p[i].programming;
        }
        else if (p[i].spec == IN)
        {
            cout << "Numerical methods: ";
            cin >> p[i].numerical;
        }
        else
        {
            cout << "Pedagogy: ";
            cin >> p[i].pedagogy;
        }
    }
}

// Обчислення середнього бала
double Average(Student s)
{
    int mark;

    if (s.spec == KN)
        mark = s.programming;
    else if (s.spec == IN)
        mark = s.numerical;
    else
        mark = s.pedagogy;

    return (s.physics + s.math + mark) / 3.0;
}

// Виведення таблиці
void Print(Student* p, int N, int* I = nullptr)
{
    string spec[] = { "KN", "IN", "ME", "FI", "TN" };

    cout << "\nStudents" << endl;

    cout << "+----+------------+------+-------+---------+------+--------+--------+----------+" << endl;
    cout << "| No |   Surname  |Course|  Spec | Physics | Math |  Prog  |Numeric | Pedagogy |" << endl;
    cout << "+----+------------+------+-------+---------+------+--------+--------+----------+" << endl;

    for (int i = 0; i < N; i++)
    {
        int j = i;

        if (I != nullptr)
            j = I[i];

        cout << "|" << setw(4) << j + 1
            << "|" << setw(12) << p[j].prizv
            << "|" << setw(6) << p[j].kurs
            << "|" << setw(7) << spec[p[j].spec]
            << "|" << setw(9) << p[j].physics
            << "|" << setw(6) << p[j].math;

        if (p[j].spec == KN)
        {
            cout << "|" << setw(8) << p[j].programming
                << "|" << setw(8) << "-"
                << "|" << setw(10) << "-" << "|";
        }
        else if (p[j].spec == IN)
        {
            cout << "|" << setw(8) << "-"
                << "|" << setw(8) << p[j].numerical
                << "|" << setw(10) << "-" << "|";
        }
        else
        {
            cout << "|" << setw(8) << "-"
                << "|" << setw(8) << "-"
                << "|" << setw(10) << p[j].pedagogy << "|";
        }

        cout << endl;
    }

    cout << "+----+------------+------+-------+---------+------+--------+--------+----------+" << endl;
}

// Порівняння студентів
bool Compare(Student a, Student b)
{
    // Порівняння за номером курсу
    if (a.kurs != b.kurs)
        return a.kurs > b.kurs;

    // Порівняння за середнім балом
    if (Average(a) != Average(b))
        return Average(a) > Average(b);

    // Порівняння за прізвищем за спаданням
    return a.prizv < b.prizv;
}

// 1. Фізично впорядкувати масив
void Sort(Student* p, int N)
{
    for (int i = 0; i < N - 1; i++)
    {
        for (int j = 0; j < N - i - 1; j++)
        {
            if (Compare(p[j], p[j + 1]))
            {
                Student tmp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = tmp;
            }
        }
    }
}

// 2. Побудувати індексний масив
void IndexSort(Student* p, int* I, int N)
{
    for (int i = 0; i < N; i++)
        I[i] = i;

    for (int i = 0; i < N - 1; i++)
    {
        for (int j = 0; j < N - i - 1; j++)
        {
            if (Compare(p[I[j]], p[I[j + 1]]))
            {
                int tmp = I[j];
                I[j] = I[j + 1];
                I[j + 1] = tmp;
            }
        }
    }
}

// 3. За допомогою бінарного пошуку знайти студента
int BinSearch(Student* p, int N, string prizv,
    int kurs, double average)
{
    int L = 0;
    int R = N - 1;

    while (L <= R)
    {
        int m = (L + R) / 2;

        double a = Average(p[m]);

        if (p[m].kurs == kurs &&
            a == average &&
            p[m].prizv == prizv)
        {
            return m;
        }

        if (p[m].kurs < kurs ||
            (p[m].kurs == kurs && a < average) ||
            (p[m].kurs == kurs && a == average &&
                p[m].prizv > prizv))
        {
            L = m + 1;
        }
        else
        {
            R = m - 1;
        }
    }

    return -1;
}

// Головна функція
int main()
{
    int N;

    cout << "Enter N: ";
    cin >> N;

    if (N <= 0)
        return 0;

    Student* p = new Student[N];
    int* I = new int[N];

    Create(p, N);

    int menu;
    string prizv;
    int kurs;
    double average;
    int found;

    do
    {
        cout << "\nMENU" << endl;
        cout << "1 - Enter students" << endl;
        cout << "2 - Print students" << endl;
        cout << "3 - Physical sorting" << endl;
        cout << "4 - Index sorting" << endl;
        cout << "5 - Binary search" << endl;
        cout << "0 - Exit" << endl;

        cout << "Choose: ";
        cin >> menu;

        switch (menu)
        {
        case 1:
            Create(p, N);
            break;

        case 2:
            Print(p, N);
            break;

            // 1. Фізично впорядкувати масив
        case 3:
            Sort(p, N);
            Print(p, N);
            break;

            // 2. Побудувати індексний масив
        case 4:
            IndexSort(p, I, N);
            Print(p, N, I);
            break;

            // 3. За допомогою бінарного пошуку знайти студента
        case 5:
            Sort(p, N);

            cout << "Surname: ";
            cin >> prizv;

            cout << "Course: ";
            cin >> kurs;

            cout << "Average: ";
            cin >> average;

            if (fabs(average -
                round(average * 3) / 3.0) > 0.005)
            {
                cout << "Student not found" << endl;
                break;
            }

            average = round(average * 3) / 3.0;

            found = BinSearch(p, N, prizv, kurs, average);

            if (found == -1)
                cout << "Student not found" << endl;
            else
                cout << "Student found: "
                << p[found].prizv << endl;

            break;

        case 0:
            break;

        default:
            cout << "Incorrect choice" << endl;
        }

    } while (menu != 0);

    delete[] p;
    delete[] I;

    return 0;
}