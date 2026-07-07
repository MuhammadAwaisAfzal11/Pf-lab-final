#include "grades.h"

double bestThreeOfFive(double q[], int n){
    if(n<=0) return 0; if(n<3){ double s=0; for(int i=0;i<n;i++) s+=q[i]; return s/n; }
    int low1=0, low2=1; if(q[low2]<q[low1]){ int t=low1; low1=low2; low2=t; }
    for(int i=2;i<n;i++){ if(q[i]<q[low1]){ low2=low1; low1=i; } else if(q[i]<q[low2]) low2=i; }
    double sum=0; int count=0; for(int i=0;i<n;i++) if(i!=low1 && i!=low2){ sum+=q[i]; count++; }
    return sum/count;
}

double computeWeightedTotal(double quiz, double asgn, double mid, double final_){ return quiz*0.10 + asgn*0.10 + mid*0.30 + final_*0.50; }

string getLetterGrade(double t){ if(t>=85) return "A"; if(t>=80) return "B+"; if(t>=70) return "B"; if(t>=65) return "C+"; if(t>=60) return "C"; if(t>=50) return "D"; return "F"; }

double gradePoint(string g){ if(g=="A") return 4.0; if(g=="B+") return 3.5; if(g=="B") return 3.0; if(g=="C+") return 2.5; if(g=="C") return 2.0; if(g=="D") return 1.0; return 0.0; }

string applyAttendancePenalty(string roll, string course, string grade){ if(getAttendancePct(roll,course)<75.0) return "F"; return grade; }

void enterMarks(){
    string roll,course,sem; cout<<"Roll: ";cin>>roll; cout<<"Course: ";cin>>course; cout<<"Semester: ";cin>>sem;
    double q[5]; for(int i=0;i<5;i++){ cout<<"Quiz "<<i+1<<" marks out of 10: ";cin>>q[i]; }
    double asgn,mid,final_; cout<<"Assignment avg out of 100: ";cin>>asgn; cout<<"Mid out of 40: ";cin>>mid; cout<<"Final out of 60: ";cin>>final_;
    double quizAvg=bestThreeOfFive(q,5)*10; double midPct=(mid/40.0)*100.0; double finalPct=(final_/60.0)*100.0;
    double total=computeWeightedTotal(quizAvg,asgn,midPct,finalPct); string grade=applyAttendancePenalty(roll,course,getLetterGrade(total));
    cout<<"Total: "<<total<<" Grade: "<<grade<<endl;
}

double computeGPA(string roll, string semester){
    vector<vector<string> > e=readTXT("enrollments.txt"); double points=0, credits=0;
    for(int i=0;i<(int)e.size();i++) if(e[i][1]==roll && e[i][3]==semester && e[i][5]=="active"){ int cr=courseCredits(e[i][2]); points += 3.0*cr; credits += cr; }
    if(credits==0) return 0; return points/credits;
}

Stats computeClassState(vector<double> v){
    Stats s; s.highest=0; s.lowest=0; s.mean=0; s.median=0; if(v.size()==0) return s;
    for(int i=0;i<(int)v.size()-1;i++) for(int j=0;j<(int)v.size()-i-1;j++) if(v[j]>v[j+1]){ double t=v[j]; v[j]=v[j+1]; v[j+1]=t; }
    s.lowest=v[0]; s.highest=v[v.size()-1]; double sum=0; for(int i=0;i<(int)v.size();i++) sum+=v[i]; s.mean=sum/v.size();
    if(v.size()%2==1) s.median=v[v.size()/2]; else s.median=(v[v.size()/2-1]+v[v.size()/2])/2.0; return s;
}
