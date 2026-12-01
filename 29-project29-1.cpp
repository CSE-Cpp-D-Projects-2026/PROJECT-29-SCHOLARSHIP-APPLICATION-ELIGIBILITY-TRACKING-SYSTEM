#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <limits>

using namespace std;

string getMandatoryString(string message)
{
    string value;

    do
    {
        cout << message;
        getline(cin, value);

        if(value.find_first_not_of(" \t") == string::npos)
        {
            cout << "This field is mandatory! Please enter again.\n";
        }

    } while(value.find_first_not_of(" \t") == string::npos);

    return value;
}


template <typename T>
T getMandatoryValue(string message)
{
    T value;
    string input;

    while(true)
    {
        cout << message;
        getline(cin, input);

        if(input.empty() ||
           input.find_first_not_of(" \t") == string::npos)
        {
            cout << "This field is mandatory! Please enter again.\n";
            continue;
        }

        stringstream ss(input);
        string extra;

        if(ss >> value && !(ss >> extra))
        {
            return value;
        }

        cout << "Invalid input! Please enter a valid value.\n";
    }
}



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

        studentid = getMandatoryValue<int>("\nEnter Student ID: ");

        while(fin >> tempid >> tempname >> tempprogram
              >> tempyear >> tempcontact >> tempschemeid
              >> tempschemeyear >> tempappref)
        {
            if(tempid == studentid)
            {
                cout << "\nStudent ID Already Exists!";
                fin.close();
                return;
            }
        }

        fin.close();

        name = getMandatoryString("Enter Name: ");

        program = getMandatoryString("Enter Program: ");

        year = getMandatoryValue<int>("Enter Student Year: ");

        contact = getMandatoryValue<long int>("Enter Contact: ");

        schemeid = getMandatoryValue<int>("Enter Scheme ID: ");

        ifstream displaySchemeFile("schemes.txt");

        int displayid, displayyear, displayamount;
        string displayname;
        float displayminmarks, displaymaxincome;
        bool displayactive;
        bool schemeDetailsFound = false;

        while(displaySchemeFile >> displayid >> displayname
              >> displayyear >> displayamount
              >> displayminmarks >> displaymaxincome
              >> displayactive)
        {
            if(displayid == schemeid)
            {
                schemeDetailsFound = true;

                cout << "\\n--- SCHEME DETAILS ---";
                cout << "\\nScheme ID: " << displayid;
                cout << "\\nScheme Name: " << displayname;
                cout << "\\nAcademic Year: " << displayyear;
                cout << "\\nBenefit Amount: " << displayamount;
                cout << "\\nMinimum Marks: " << displayminmarks;
                cout << "\\nMaximum Income: " << displaymaxincome;
                cout << "\\nStatus: "
                     << (displayactive ? "Active" : "Inactive");
                cout << "\\n";

                break;
            }
        }

        displaySchemeFile.close();

        if(!schemeDetailsFound)
        {
            cout << "\\nScheme ID Not Found!";
        }

        schemeyear = getMandatoryValue<int>("Enter Scheme Academic Year: ");

        appref = getMandatoryString("Enter Application Reference: ");

        marks = getMandatoryValue<float>("Enter Student Marks: ");

        annualincome = getMandatoryValue<float>("Enter Annual Income: ");

        ifstream schemeFile("schemes.txt");

        int id, schemeyr, amount;
        string schemename;
        float minmarks, maxincome;
        bool active;

        bool found = false;
        bool eligible = true;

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
                    eligible = false;
                }

                if(annualincome >= maxincome)
                {
                    cout << "\nAnnual Income Criteria Not Satisfied!";
                    eligible = false;
                }

                if(eligible)
                {
                    cout << "\nApplication Eligible!";
                }
                else
                {
                    cout << "\nApplication Not Eligible!";
                }

                break;
            }
        }

        schemeFile.close();

        if(!found)
        {
            cout << "\nScheme ID or Academic Year Not Found!";
            return;
        }

    

        cout << "\n--- APPLICATION REVIEW ---\n";

        reviewer = getMandatoryString("Enter Reviewer Name: ");

        decisiondate = getMandatoryString("Enter Decision Date (DD-MM-YYYY): ");

    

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


        if(!eligible)
        {
            approvalamount = 0;
            reviewstatus = "Rejected";

            cout << "\nApplication Rejected!";
            cout << "\nApproval Amount: 0";
        }
        else
        {
            approvalamount = getMandatoryValue<int>("Enter Approval Amount: ");

            reviewstatus = "Pending";

            int decision;

            cout << "\nCurrent Status: " << reviewstatus;

            cout << "\n1. Approve";
            cout << "\n2. Reject";
            cout << "\n3. Keep Pending";

            decision = getMandatoryValue<int>("\nEnter Decision: ");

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

        ofstream reviewfile("reviews.txt", ios::app);

        reviewfile << studentid << " "
                   << reviewer << " "
                   << decisiondate << " "
                   << reviewstatus << " "
                   << approvalamount << " "
                   << reviewremarks << endl;

        reviewfile.close();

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

        choice = getMandatoryValue<int>("Enter your choice: ");

        if(choice == 1)
        {
            Scholarship x;

            x.id = getMandatoryValue<int>("Enter Scheme ID: ");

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

    

            x.name = getMandatoryString("Enter Scheme Name: ");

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

        

            x.year = getMandatoryValue<int>("Enter Academic Year: ");

            x.amount = getMandatoryValue<int>("Enter Benefit Amount: ");

            x.minmarks = getMandatoryValue<float>("Enter Minimum Marks: ");

            x.maxincome = getMandatoryValue<float>("Enter Maximum Family Income: ");

            x.active = true;

            s.push_back(x);

            saveSchemes(s);

            cout << "\nScheme Added Successfully!";
        }

        else if(choice == 2)
        {
            

            int searchid;

            searchid = getMandatoryValue<int>("Enter Scheme ID to Display: ");

            bool found = false;

            for(int i = 0; i < s.size(); i++)
            {
                if(s[i].id == searchid)
                {
                    found = true;

                    cout << "\n--- SCHEME DETAILS ---";

                    cout << "\nScheme ID: " << s[i].id;
                    cout << "\nScheme Name: " << s[i].name;
                    cout << "\nAcademic Year: " << s[i].year;
                    cout << "\nBenefit Amount: " << s[i].amount;
                    cout << "\nMinimum Marks: " << s[i].minmarks;
                    cout << "\nMaximum Income: " << s[i].maxincome;

                    cout << "\nStatus: "
                         << (s[i].active ? "Active" : "Inactive");

                    cout << "\n";

                    break;
                }
            }

            if(!found)
            {
                cout << "\nScheme ID Not Found!";
            }
        }

        else if(choice == 3)
        {
            int id;

            id = getMandatoryValue<int>("Enter Scheme ID: ");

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

            id = getMandatoryValue<int>("Enter Scheme ID: ");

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