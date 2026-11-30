#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;

struct Scholarship
{
    int id;
    string name;
    int year;
    int amount;
    float minmarks;
    float maxincome;
    bool active;
};

void saveSchemes(vector<Scholarship>& s)
{
    ofstream fout("schemes.txt");

    for(int i = 0; i < s.size(); i++)
    {
    
        fout << s[i].id << " "
             << s[i].name << " "
             << s[i].year << " "
             << s[i].amount << " "
             << s[i].minmarks << " "
             << s[i].maxincome << " "
             << s[i].active << endl;
    }

    fout.close();
}

void loadSchemes(vector<Scholarship>& s)
{
    ifstream fin("schemes.txt");

    Scholarship x;

    while(fin >> x.id >> x.name
          >> x.year >> x.amount
          >> x.minmarks >> x.maxincome
          >> x.active)
    {
        s.push_back(x);
    }

    fin.close();
}

class application
{
public:

    int studentid;
    string name;
    string program;
    int year;
    long int contact;
    int schemeid;
    int schemeyear;
    string appref;
    float marks;
    float annualincome;

    // Review Details
    string reviewer;
    string decisiondate;
    string reviewremarks;
    int approvalamount;
    string reviewstatus;

    void input()
    {
        ifstream fin("students.txt");

        int tempid, tempyear, tempschemeid, tempschemeyear;
        long int tempcontact;
        string tempname, tempprogram, tempappref;

        cout << "\nEnter Student ID: ";
        cin >> studentid;

        while(fin >> tempid >> tempname >> tempprogram
              >> tempyear >> tempcontact >> tempschemeid
              >> tempschemeyear >> tempappref)
        {
            if(tempid == studentid)
            {
                cout << "Student ID Already Exists!";
                fin.close();
                return;
            }
        }

        fin.close();

        cout << "Enter Name: ";
        cin >> name;

        cout << "Enter Program: ";
        cin >> program;

        cout << "Enter Student Year: ";
        cin >> year;

        cout << "Enter Contact: ";
        cin >> contact;

        cout << "Enter Scheme ID: ";
        cin >> schemeid;

        cout << "Enter Scheme Academic Year: ";
        cin >> schemeyear;

        cout << "Enter Application Reference: ";
        cin >> appref;

        cout << "Enter Student Marks: ";
        cin >> marks;

        cout << "Enter Annual Income: ";
        cin >> annualincome;

        ifstream schemeFile("schemes.txt");

        int id, schemeyr, amount;
        string schemename;
        float minmarks, maxincome;
        bool active;

        bool found = false;

        while(schemeFile >> id >> schemename
              >> schemeyr >> amount
              >> minmarks >> maxincome >> active)
        {
            if(id == schemeid && schemeyr == schemeyear)
            {
                found = true;

                if(!active)
                {
                    cout << "\nScheme is Inactive. Application Rejected!";
                    schemeFile.close();
                    return;
                }

                if(marks < minmarks)
                {
                    cout << "\nMinimum Marks Criteria Not Satisfied!";
                }

                if(annualincome >= maxincome)
                {
                    cout << "\nAnnual Income Criteria Not Satisfied!";
                }

                cout << "\nApplication Eligible!";
                break;
            }
        }

        schemeFile.close();

        if(!found)
        {
            cout << "\nScheme ID or Academic Year Not Found!";
            return;
        }

        // REVIEW DETAILS

        cout << "\n--- APPLICATION REVIEW ---\n";

        cout << "Enter Reviewer Name: ";
        cin >> reviewer;

        cout << "Enter Decision Date (DD-MM-YYYY): ";
        cin >> decisiondate;

        // AUTOMATIC REMARKS

        reviewremarks = "";

        if(marks < minmarks)
        {
            reviewremarks += "Minimum marks criteria not satisfied. ";
        }

        if(annualincome >= maxincome)
        {
            reviewremarks += "Annual income criteria not satisfied. ";
        }

        if(reviewremarks == "")
        {
            reviewremarks = "All eligibility criteria satisfied.";
        }

        cout << "\nAutomatic Remarks: " << reviewremarks;

        // APPROVAL AND STATUS

        if(marks < minmarks || annualincome >= maxincome)
        {
            approvalamount = 0;
            reviewstatus = "Rejected";

            cout << "\nApplication Rejected!";
            cout << "\nApproval Amount: 0";
        }
        else
        {
            cout << "\nEnter Approval Amount: ";
            cin >> approvalamount;

            reviewstatus = "Pending";

            int decision;

            cout << "\nCurrent Status: " << reviewstatus;

            cout << "\n1. Approve";
            cout << "\n2. Reject";
            cout << "\n3. Keep Pending";

            cout << "\nEnter Decision: ";
            cin >> decision;

            if(reviewstatus == "Pending")
            {
                if(decision == 1)
                {
                    reviewstatus = "Approved";
                }
                else if(decision == 2)
                {
                    reviewstatus = "Rejected";
                }
                else if(decision == 3)
                {
                    reviewstatus = "Pending";
                }
                else
                {
                    cout << "\nInvalid Decision!";
                    return;
                }
            }
        }

        // SAVE REVIEW DETAILS

        ofstream reviewfile("reviews.txt", ios::app);

        reviewfile << studentid << " "
                   << reviewer << " "
                   << decisiondate << " "
                   << reviewstatus << " "
                   << approvalamount << " "
                   << reviewremarks << endl;

        reviewfile.close();

        // SAVE STUDENT DETAILS

        ofstream fout("students.txt", ios::app);

        fout << studentid << " " << name << " "
             << program << " " << year << " "
             << contact << " " << schemeid << " "
             << schemeyear << " " << appref << endl;

        fout.close();

        cout << "\nApplication Submitted Successfully!";

        cout << "\n--- REVIEW SUMMARY ---";
        cout << "\nReviewer: " << reviewer;
        cout << "\nDecision Date: " << decisiondate;
        cout << "\nStatus: " << reviewstatus;
        cout << "\nApproval Amount: " << approvalamount;
        cout << "\nRemarks: " << reviewremarks;
    }
};

int main()
{
    ofstream createStudent("students.txt", ios::app);
    createStudent.close();

    ofstream createScheme("schemes.txt", ios::app);
    createScheme.close();

    vector<Scholarship>s;

    loadSchemes(s);

    int choice;

    do
    {
        cout << "\n\n--- SCHOLARSHIP MANAGEMENT ---\n";
        cout << "1. Add Scheme\n";
        cout << "2. Display Schemes\n";
        cout << "3. Activate Scheme\n";
        cout << "4. Deactivate Scheme\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if(choice == 1)
        {
            Scholarship x;

            cout << "Enter Scheme ID: ";
            cin >> x.id;

            bool duplicate = false;

            for(int i = 0; i < s.size(); i++)
            {
                if(s[i].id == x.id)
                {
                    duplicate = true;
                    break;
                }
            }

            if(duplicate)
            {
                cout << "\nScheme ID Already Exists!";
                continue;
            }

            cin.ignore();

            cout << "Enter Scheme Name: ";
            getline(cin, x.name);

            bool nameExists = false;

            for(int i = 0; i < s.size(); i++)
            {
                if(s[i].name == x.name)
                {
                    nameExists = true;
                    break;
                }
            }

            if(nameExists)
            {
                cout << "\nScheme Name Already Exists!";
                continue;
            }

            cout << "Enter Academic Year: ";
            cin >> x.year;

            cout << "Enter Benefit Amount: ";
            cin >> x.amount;

            cout << "Enter Minimum Marks: ";
            cin >> x.minmarks;

            cout << "Enter Maximum Family Income: ";
            cin >> x.maxincome;

            x.active = true;

            s.push_back(x);

            saveSchemes(s);

            cout << "\nScheme Added Successfully!";
        }

        else if(choice == 2)
        {
            if(s.empty())
            {
                cout << "\nNo Schemes Available!";
            }

            for(int i = 0; i < s.size(); i++)
            {
                cout << "\nScheme ID: " << s[i].id;
                cout << "\nScheme Name: " << s[i].name;
                cout << "\nAcademic Year: " << s[i].year;
                cout << "\nBenefit Amount: " << s[i].amount;
                cout << "\nMinimum Marks: " << s[i].minmarks;
                cout << "\nMaximum Income: " << s[i].maxincome;

                cout << "\nStatus: "
                     << (s[i].active ? "Active" : "Inactive");

                cout << "\n";
            }
        }

        else if(choice == 3)
        {
            int id;

            cout << "Enter Scheme ID: ";
            cin >> id;

            bool found = false;

            for(int i = 0; i < s.size(); i++)
            {
                if(s[i].id == id)
                {
                    s[i].active = true;

                    saveSchemes(s);

                    cout << "\nStatus Activated Successfully!";

                    found = true;
                    break;
                }
            }

            if(!found)
            {
                cout << "\nScheme ID Not Found!";
            }
        }

        else if(choice == 4)
        {
            int id;

            cout << "Enter Scheme ID: ";
            cin >> id;

            bool found = false;

            for(int i = 0; i < s.size(); i++)
            {
                if(s[i].id == id)
                {
                    s[i].active = false;

                    saveSchemes(s);

                    cout << "\nStatus Deactivated Successfully!";

                    found = true;
                    break;
                }
            }

            if(!found)
            {
                cout << "\nScheme ID Not Found!";
            }
        }

        else if(choice == 5)
        {
            cout << "\nExiting Program...";
        }

        else
        {
            cout << "\nInvalid Choice!";
        }

    } while(choice != 5);

    application a;

    a.input();

    return 0;
}