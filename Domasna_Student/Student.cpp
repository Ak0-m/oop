#include <cstring>
#include <iostream>
#include <stdexcept>

class Student
{
    char index[7];
    char *ime;
    float prosek;
    int year;

    void _copy(const Student &orig)
    {
        this->prosek = orig.prosek;
        this->year = orig.year;

        std::strncpy(this->index, orig.index, 6);
        this->index[6] = '\0';

        this->ime = new char[strlen(orig.ime) + 1];
        strncpy(this->ime, orig.ime, strlen(orig.ime));
        this->ime[strlen(orig.ime)] = '\0';
    }

  public:
    Student(const char id[] = "", const char *ime = "", float prosek = 0, int year = 0) : prosek(prosek), year(year)
    {
        std::strncpy(this->index, id, 6);
        this->index[6] = '\0';

        this->ime = new char[strlen(ime) + 1];
        strncpy(this->ime, ime, strlen(ime));
        this->ime[strlen(ime)] = '\0';
    }

    Student(const Student &orig)
    {
        _copy(orig);
    }

    Student& operator=(const Student &rhs)
    {
        if (this != &rhs)
        {
            delete[] ime;

            _copy(rhs);
        }
        return *this;
    }

    Student &operator++()
    {
        this->year++;
        return *this;
    }

    Student operator++(int)
    {
        Student t(*this);
        this->year++;
        return t;
    }

    bool operator>(const Student &rhs) const
    {
        return this->prosek > rhs.prosek;
    }

    const char *getIndex() const
    {
        return this->index;
    }    

    float getProsek() const
    {
        return this->prosek;
    }   

    ~Student()
    {
        delete[] this->ime;
    }

    friend std::ostream &operator<<(std::ostream &out, const Student &s)
    {
        out << s.index << " " << s.ime << " " << s.prosek << " " << s.year << "\n";
        return out;
    }
};

class Group
{
  private:
    Student *students;
    int num_students = 0;

    void copy(Student *s1, Student *s2, int s_num)
    {
        for (int i = 0; i < s_num; ++i)
        {
            s1[i] = s2[i];
        }
    }    

  public:
    Group(Student *s = nullptr, int s_num = 0)
    {
        this->num_students = s_num;
        this->students = new Student[this->num_students];

        this->copy(this->students, s, this->num_students);
    }
    Group(const Group &g)
    {
        this->num_students = g.num_students;
        this->students = new Student[this->num_students];

        this->copy(this->students, g.students, this->num_students);
    }
    Group& operator=(const Group &g)
    {
        if (this == &g)
        {
            return *this;
        }
        this->num_students = g.num_students;
        delete[] this->students;
        this->students = new Student[this->num_students];

        this->copy(this->students, g.students, this->num_students);
        return *this;
    }
    Group& operator+=(Student s)
    {
        Student *n_s = new Student[this->num_students + 1];
        this->copy(n_s, this->students, num_students);
        n_s[num_students++] = s;
        delete[] this->students;
        this->students = n_s;
        return *this;
    }
    Group operator++(int)
    {
        Group tmp(*this);
        for (int i = 0; i < this->num_students; ++i)
        {
            this->students[i]++;
        }
        return tmp;
    }
    Student &operator[](const char idx[7])
    {
        for (int i = 0; i < this->num_students; ++i)
        {
            if (strcmp(this->students[i].getIndex(), idx) == 0)
            {
                return this->students[i];
            }
        }
        throw std::invalid_argument("No studnent with that index");
    }
    void awards()
    {
        for (int i = 0; i < this->num_students; ++i)
        {
            if (this->students[i].getProsek() == 10.0)
            {
                std::cout<<this->students[i];
            }    
        }
    }
    void highestAverageGrade()
    {
        float mx = 0.0;
        for (int i = 0; i < this->num_students; ++i)
        {
            if (this->students[i].getProsek() > mx)
            {
                mx = this->students[i].getProsek();
            }
        }
        std::cout<<"Highest average grade: "<<mx<<"\n";
    }    

    friend std::ostream &operator<<(std::ostream &out, const Group &g)
    {
        for (int i = 0; i < g.num_students; ++i)
        {
            out<<g.students[i];
        }
        return out;
    }
    ~Group()
    {
        delete[] this->students;
    }    
}; 

int main()
{
    using namespace std;
    Student u1("251001", "Martina Martinovska", 9.5, 3);
    Student u2("251002", "Darko Darkoski", 7.3, 2);
    Student u3("251003", "Angela Angelovska", 10, 3);

    Group p;
    p += u1;
    p += u2;
    p += u3;

    cout << p;
    
    cout << "Student so index 251002" << endl;
    cout << p["251002"] << endl;
    cout << "Nagradeni:" << endl;
    p.awards();
    cout << endl;
    p.highestAverageGrade();
    cout << endl;
        
    u2++;
    cout << p;
    cout << endl;
    p++;
    cout << p;

    return 0;
}
