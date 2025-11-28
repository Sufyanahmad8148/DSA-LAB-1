#include<iostream>
#include<cmath>
using namespace std;
class Polynomial{
   private:
	int *coeff;
	int *expo;
	int size;
   public:
   	Polynomial(){
   		size=0;
   		coeff=nullptr;
   		expo=nullptr;
     } 
	Polynomial(const Polynomial &rhs)
	{
		size=rhs.size;
		coeff=new int[size];
		expo=new int[size];
		for(int i=0;i<size;i++)
		{
			coeff[i]=rhs.coeff[i];
			expo[i]=rhs.expo[i];
		}
	}
	~Polynomial(){
	  delete[] coeff;
	  delete[] expo;
	}
	int getdegree()
	{ if (size == 0) return -1;
	 int max=expo[0];
	    for(int i=1;i<size;i++)
	    {
	    	if(max<expo[i]){
	    		max=expo[i];
			}
		}
		return max;
	}
	int getcoefficient(int power){
			for(int i=0;i<size;i++){
				if(expo[i]==power){
					return coeff[i];
				}
			}return 0;
	}
	void addterm(int coefficient,int power){
		for(int i=0;i<size;i++){
			if(expo[i]==power){
				coeff[i]+=coefficient;
				return;
			}
		}
		
		int *newcoeff=new int[size+1];
		int *newexpo=new int[size+1];
		for(int i=0;i<size;i++){
			newcoeff[i]=coeff[i];
			newexpo[i]=expo[i];
		}
		newcoeff[size]=coefficient;
		newexpo[size]=power;
		delete[]coeff;
		delete[]expo;
		coeff=newcoeff;
		expo=newexpo;
		size++;
	} 
	Polynomial operator+(const Polynomial& rhs){
		Polynomial result;
				for(int i=0;i<size;i++)
             {
             	result.addterm(coeff[i],expo[i]);
			 }
			 		for(int j=0;j<rhs.size;j++){
			 			result.addterm(rhs.coeff[j],rhs.expo[j]);
					 }
					 return result;
				}
					 
	Polynomial operator-(const Polynomial& rhs){
		Polynomial result;
				for(int i=0;i<size;i++)
             {
             	result.addterm(coeff[i],expo[i]);
			 }
			 		for(int j=0;j<rhs.size;j++){
			 			result.addterm(-rhs.coeff[j],rhs.expo[j]);
					 }
					 return result;
	}
	Polynomial operator*(const Polynomial& rhs)
	{ Polynomial result;
		for(int i=0;i<size;i++){
			for(int j=0;j<rhs.size;j++){
				int newcoeff=coeff[i]*rhs.coeff[j];
				int newexpo=expo[i]+rhs.expo[j];
				result.addterm(newcoeff,newexpo);
			}
		}
		return result;
	}
	
	Polynomial& operator=(const Polynomial &rhs){
		if(this==&rhs){
			return *this;
		}
		delete[]coeff;
		delete[]expo;
		 
		size=rhs.size;
		coeff=new int[size];
		expo=new int[size];
		
		for(int i=0;i<size;i++){
			coeff[i]=rhs.coeff[i];
			expo[i]=rhs.expo[i];
		}
		return *this;
		
	}
	
	Polynomial derivative(){
		Polynomial result;
		for(int i=0;i<size;i++)
		{ if(expo[i]!=0){
		
			int newcoeff=coeff[i]*expo[i];
			int newexpo=expo[i]-1;
			result.addterm(newcoeff,newexpo);
	    	}
	   }
		return result;
	}
	
	Polynomial antiderivative(){
		Polynomial result;
		for(int i=0;i<size;i++){
			double newcoeff=coeff[i]/(expo[i]+1);
			double newexpo=expo[i]+1;
		    result.addterm(newcoeff,newexpo);
		}
		return result;
	}
	
	
	int operator()(int x){
		int result=0;
		for(int i=0;i<size;i++)
		{
			result+=coeff[i]*static_cast<int>(pow(x,expo[i]));
		}return result;
	}
	
	void clear(){
		delete[]coeff;
		delete[]expo;
		coeff=nullptr;
		expo=nullptr;
		size=0;
	}
	
	//ostream& operator<<(ostream &out, const Polynomial &p) {
	//	if (p.size == 0) {
     //       out << "0" << endl;
       //     return;
      //  }
		//	for(int i=0;i<p.size;i++){
		//out<<p.coeff[i]<<"x^"<<p.expo[i];
		 //if (i != p.size - 1) out << " + ";
     	//}
     	//out<<endl;
		//return out;
	//}
	void display(){
		if (size == 0) {
            cout << "0" << endl;
            return;
        }
			for(int i=0;i<size;i++){
		cout<<coeff[i]<<"x^"<<expo[i];
		 if (i != size - 1) cout << " + ";
     	}
     	cout<<endl;
	}
	
};
int main(){
	Polynomial p1;
	p1.addterm(2,3);
	p1.addterm(4,5);
	p1.addterm(6,7);
    p1.display();
    
	cout<<"Degree is :"<<p1.getdegree()<<endl;
	cout<<"Coefficient is:"<<p1.getcoefficient(3)<<endl;
	cout<<"value at x= 2"<<p1(2)<<endl;
	
	Polynomial p2;
	p2.addterm(3,3);
	p2.addterm(6,2);
	p2.addterm(4,5);
    p2.display();
    
    Polynomial d;
	cout<<"Derivative of p2:";
    d=p2.derivative();
	d.display();
	
	Polynomial ad;
	ad=p1.antiderivative();
	cout<<"Anti derivative of p1 is:";
	ad.display();
	
	cout<<"Degree is :"<<p2.getdegree()<<endl;
	cout<<"Coefficient is:"<<p2.getcoefficient(3)<<endl;
	cout<<"value at x= 2"<<p2(2)<<endl;
	
	Polynomial sum=p1+p2;
	cout<<"After SUM is:";
	sum.display();
	Polynomial diff=p1-p2;
	cout<<"After Difference is:";
	diff.display();
	Polynomial mul=p1*p2;
	cout<<"After mutiply is:";
	mul.display();
	p1.clear();
	cout<<"After clear p1:";
	p1.display();
	

}









