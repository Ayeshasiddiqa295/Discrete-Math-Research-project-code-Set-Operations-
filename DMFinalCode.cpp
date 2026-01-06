/* 
   This program implements "SET OPERATIONS VISUALIZER"
   REAL-WORLD SCENARIO:
   -----------------------------------------
   Set A  -> Students enrolled in Course A
   Set B  -> Students enrolled in Course B
   Each element represents a Student ID
*/

#include <iostream>
using namespace std;

// Arrays representing student IDs in Course A and Course B
int A[50], B[50];

// sizeA -> number of students in Course A
// sizeB -> number of students in Course B
int sizeA, sizeB;

// inter[] -> students enrolled in BOTH courses
int inter[50];
int count = 0;

bool found = false; // Checks if common students exist

/* 
   Function: ven()
   Purpose:
   Displays a console-based Venn Diagram
   Scenario Mapping:
   - Set A only        -> Students only in Course A
   - Intersection     -> Students enrolled in BOTH courses
   - Set B only        -> Students only in Course B
*/
void ven()
{
    count = 0;
    found = false;

    // Students only enrolled in Course A
    cout << "Set A only:        ";
    for (int i = 0; i < sizeA; i++)
    {
        bool common = false;
        for (int j = 0; j < sizeB; j++)
        {
            if (A[i] == B[j])
                common = true;
        }
        if (!common)
            cout << A[i] << " ";
    }

    // Students enrolled in BOTH courses
    cout << endl << "Intersection:      ";
    for (int i = 0; i < sizeA; i++)
    {
        for (int j = 0; j < sizeB; j++)
        {
            if (A[i] == B[j])
            {
                cout << A[i] << " ";
                inter[count] = A[i];
                count++;
                found = true;
                break;
            }
        }
    }
    if (!found)
        cout << "None";

    // Students only enrolled in Course B
    cout << endl << "Set B only:        ";
    for (int i = 0; i < sizeB; i++)
    {
        bool common = false;
        for (int j = 0; j < sizeA; j++)
            if (B[i] == A[j])
                common = true;
        if (!common)
            cout << B[i] << " ";
    }
}
/*
   Function: uni()
   Scenario:
   Students enrolled in AT LEAST ONE course (Course A or Course B)
*/
void uni()
{
    cout << "==============================================" << endl;
    cout << "         VENN DIAGRAM : UNION (A U B)         " << endl;
    cout << "==============================================" << endl;

    ven(); // Shows enrollment distribution

    cout << endl << "Students in at least one course (A U B): {";
    bool first = true;

    // All students from Course A
    for (int i = 0; i < sizeA; i++)
    {
        if (!first) cout << ",";
        cout << A[i];
        first = false;
    }

    // Add students from Course B not already in Course A
    for (int i = 0; i < sizeB; i++)
    {
        bool exist = false;
        for (int j = 0; j < sizeA; j++)
        {
            if (B[i] == A[j])
            {
                exist = true;
                break;
            }
        }
        if (!exist)
        {
            if (!first) cout << ",";
            cout << B[i];
            first = false;
        }
    }

    cout << "}" << endl;
    cout << "==============================================" << endl;
}

/*
   Function: intersection()
   Scenario:
   Students enrolled in BOTH Course A and Course B
*/
void intersection()
{
    cout << "=====================================================" << endl;
    cout << "          VENN DIAGRAM : INTERSECTION (A ∩ B)       " << endl;
    cout << "=====================================================" << endl;

    ven();

    cout << endl << "Students in both courses :  {";
    for (int i = 0; i < count; i++)
    {
        cout << inter[i];
        if (i != count - 1)
            cout << ",";
    }
    cout << "}" << endl;
    cout << "==============================================" << endl;
}

/*
   Function: difference()
   Scenario:
   Students enrolled ONLY in Course A (not in Course B)
*/
void difference()
{
    cout << "==============================================" << endl;
    cout << "        VENN DIAGRAM : DIFFERENCE (A - B)     " << endl;
    cout << "==============================================" << endl;

    ven();

    cout << endl << "Students only in Course A (A - B): { ";
    for (int i = 0; i < sizeA; i++)
    {
        bool exists = false;
        for (int j = 0; j < sizeB; j++)
        {
            if (A[i] == B[j])
                exists = true;
        }
        if (!exists)
        {
            cout << A[i];
            if (i != sizeA - 1)
                cout << ",";
        }
    }

    cout << "}" << endl;
    cout << "==================================================" << endl;
}

/*
   Function: cartesian_product()
   Scenario:
   Possible project partner pairs between
   students of Course A and Course B
*/
void cartesian_product()
{
    cout << "===============================================" << endl;
    cout << "            CARTESIAN PRODUCT                  " << endl;
    cout << "===============================================" << endl << endl;

    cout << "Project pairings = {";
    for (int i = 0; i < sizeA; i++)
    {
        for (int j = 0; j < sizeB; j++)
        {
            cout << "(" << A[i] << "," << B[j] << ")";
            if (i < sizeA - 1)
                cout << ",";
        }
    }
    cout << "}" << endl << endl;
    cout << "-----------------------------------------------" << endl;
}

/*
   Function: powerSet()
   Scenario:
   All possible study group combinations
   from a course
*/
void powerSet(int set[], int index, int size, int subset[], int top)
{
    if (index == size)
    {
        cout << "{";
        for (int i = 0; i < top; i++)
        {
            cout << subset[i];
            if (i != top - 1)
                cout << ",";
        }
        cout << "}" << endl;
        return;
    }
    powerSet(set, index + 1, size, subset, top);       // Exclude student
    subset[top] = set[index];           // Include student
    powerSet(set, index + 1, size, subset, top+1);
}

/*
   Main Menu:
   User enters student IDs for Course A and Course B
   Then chooses required academic analysis
*/
/*
   Main Menu:
   Real-world Scenario:
   -----------------------------
   Set A -> Students enrolled in Course A
   Set B -> Students enrolled in Course B
*/
void main_menu()
{
    cout << "*****************************************************************************************" << endl;
    cout << "                   SET OPERATIONS VISUALIZER (STUDENT ENROLLMENT SYSTEM)" << endl;
    cout << "*****************************************************************************************" << endl;

    // Menu options shown to user
    cout << "Choose an option to analyze course enrollments:\n";
    cout << "Press 1 : Students enrolled in at least ONE course (UNION)\n";
    cout << "Press 2 : Students enrolled in BOTH courses (INTERSECTION)\n";
    cout << "Press 3 : Students enrolled ONLY in Course A (DIFFERENCE)\n";
    cout << "Press 4 : Possible project pairings between courses (CARTESIAN PRODUCT)\n";
    cout << "Press 5 : Possible study groups (POWER SET)\n";
    cout << "Press 0 : Exit the program\n";
    cout << "*****************************************************************************************" << endl;

    // Input for Course A students
    cout << "Enter the Size of Set A (Course A Students): ";
    cin >> sizeA;

    cout << "Enter Student IDs of Course A: ";
    for (int i = 0; i < sizeA; i++)
    {
        cin >> A[i];
    }

    // Input for Course B students
    cout << "Enter the Size of Set B (Course B Students): ";
    cin >> sizeB;

    cout << "Enter Student IDs of Course B: ";
    for (int i = 0; i < sizeB; i++)
    {
        cin >> B[i];
    }

    while (true)
    {
        int option;
        cout << "\nEnter your choice from the menu: ";
        cin >> option;

        switch (option)
        {
        case 1:
            uni();            // Students in at least one course
            break;
        case 2:
            intersection();   // Students in both courses
            break;
        case 3:
            difference();     // Students only in Course A
            break;
        case 4:
            cartesian_product(); // Project pairings
            break;
        case 5:
            cout << "\nPower set of Course A Students = " << endl;
            int subset[50];
            powerSet(A, 0, sizeA, subset,0);

            cout << "\n\nPower set of Course B Students = " << endl;
            powerSet(B, 0, sizeB, subset, 0);
            break;
        case 0:
            cout << "\nExiting the program...\n";
            return;
        default:
            cout << "Invalid choice! Please select a valid option.\n";
        }
    }
}

// Program execution starts here
int main()
{
    main_menu();
    return 0;
}
