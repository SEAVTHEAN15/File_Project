#include<iostream>
#include<fstream>
using namespace std;
class Students{
	private:
		int id,n;
		char name[100];
		char gender;
		float avg;
		char grade[100];
		int deleteId;
	public:
		Students(){
			id = 0;
			name[n] = ' ';
			gender = ' ';
			avg = 0.00;
			grade[n] = ' ';
		}
		Students(int id, char name, char gender, char grade){
			this->id = id;
			this->name[n] = name;
			this->gender = gender;
			this->avg = avg;
			this->grade[n] = grade;
		}
		static void Header(){
			cout<<"ID\tName\tGender\tAverage\tGrade\n";
		}
		void Input(){
			cout<<"ID : ";cin>>id;
			cout<<"Name : ";cin>>name;
			cout<<"Gender : ";cin>>gender;
			cout<<"Average : ";cin>>avg;
			cout<<"Grade : ";cin>>grade;
		}
		void Display(){
			cout<<id<<"\t"<<name<<"\t"<<gender<<"\t"<<avg<<"\t"<<grade<<endl;
		}
		
		void setID(int i){
			id = i;
		}
		void setName(char na){
			name[n] = na;
		}
		void setGender(char gen){
			gender = gen;
		}
		void setAverage(float a){
			avg = a;
		}
		void setGrade(int g){
			grade[n] = g;
		}
		int getID(){
			return id;
		}
		string getName(){
			return name;
		}
		char getGender(){
			return gender;
		}
		float getAverage(){
			return avg;
		}
		char getGrade(){
			return grade[n];
		}
		void deleteRecordByID(int deleteID) {
		    ifstream inFile("FileProject.bin", ios::binary);
		    if (!inFile) {
		        cout << "Error opening file for reading." << endl;
		        return;
		    }
		
		    ofstream outFile("temp.bin", ios::binary);
		    if (!outFile) {
		        cout << "Error opening temporary file for writing." << endl;
		        return;
		    }
		
		    Students student;
		    bool found = false;
		
		    while (inFile.read((char*)&student, sizeof(Students))) {
		        if (student.getID() == deleteID) {
		            found = true;
		            cout << "Deleted record: ";
		            student.Display();
		        } else {
		            outFile.write((char*)&student, sizeof(Students));
		        }
		    }
		
		    inFile.close();
		    outFile.close();
		
		    if (found) {
		        remove("FileProject.bin");
		        rename("temp.bin", "FileProject.bin");
		        cout << "Record successfully deleted." << endl;
		    } else {
		        remove("temp.bin");
		        cout << "Record not found." << endl;
		    }
		}
		void updateRecordByID(int updateID) {
        fstream file("FileProject.bin", ios::in | ios::out | ios::binary);
        if (!file) {
            cout << "Error opening file." << endl;
            return;
        }

        Students student;
        bool found = false;
        streampos pos;

        while (!file.eof()) {
            pos = file.tellg();
            if (file.read((char*)&student, sizeof(Students))) {
                if (student.getID() == updateID) {
                    cout << "Old Record:\n";
                    student.Display();
                    cout << "\nEnter new details:\n";
                    student.Input();
                    file.seekp(pos);
                    file.write((char*)&student, sizeof(Students));
                    found = true;
                    cout << "Record updated successfully." << endl;
                    break;
                }
            }
        }

        if (!found) {
            cout << "Record not found." << endl;
        }

        file.close();
    }
};


int main(){
	int op,i,n,j;
	Students d;
	do{
		cout<<"========= Menu ========="<<endl;
		cout<<"1. Write "<<endl;
		cout<<"2. Read "<<endl;
		cout<<"3. Delete "<<endl;
		cout<<"4. Update "<<endl;
		cout<<"0. Exit "<<endl;
		cout<<"========================="<<endl;
		cout<<"Choose your option : ";cin>>op;
		
		switch(op){
			case 1: {
				cout<<"======= Write ======="<<endl;
				Students stu;
				stu.Input();
				ofstream obj("FileProject.bin" , ios::binary|ios::app);
				obj.write((char*)&stu , sizeof(Students));
				obj.close();
				break;
			}
			case 2: {
				cout<<"======= Read ======="<<endl;
				Students tmp;
				ifstream obj1;
				Students::Header();
				obj1.open("FileProject.bin" , ios::binary);
				while(!obj1.eof()){
					if(obj1.read((char*)&tmp  , sizeof(Students))){
						tmp.Display();cout<<endl;
					}
				
				}
				 	obj1.close();
				break;
			}
			case 3: {
				cout<<"======= Delete ======="<<endl;
				int deleteID;
                cout << "Input ID to Delete: "; cin >> deleteID;
                d.deleteRecordByID(deleteID);
		
				break;
			}
			case 4: {
				cout<<"======= Update ======="<<endl;
				int updateId;
				cout<<"Input old ID to Update : ";cin>>updateId;
				d.updateRecordByID(updateId);
				break;
			}
		}
	}while(op!=0);
	
	return 0;
}
