#include"polynomial.h"
#include<iostream>

using namespace std ;

// for virtual definations were required so had to do these but no chnage in header 
void Polynomial::insertTerm(int, int) { }
std::string Polynomial::toString() const { return ""; }
Polynomial* Polynomial::add(const Polynomial&) const { return nullptr; }
Polynomial* Polynomial::multiply(const Polynomial&) const { return nullptr; }
Polynomial* Polynomial::derivative() const { return nullptr; }



// depicting Node
class Term{
 public :
    int coefficient ;
    int exponent ;
    Term* next ;
};


//inheretence
class PolynomialList : public Polynomial{

public:
Term* start  = nullptr ;
Term* Last = nullptr;

public :

/*
        Term* curr = start;
        while (curr) {
            Term* next = curr->next;
            delete curr;
            curr = next;
        }
        start = nullptr;
        Last = nullptr;
    };*/

void insertTerm(int coefficient, int exponent) {
    if(exponent < 0) {cout<<"Exponent cannot be negative";
    return ;}
    else if(coefficient == 0){
        cout<<"Coefficient is zero , no effect";
        return ;
    }

        Term* newterm = new Term;
        newterm->coefficient = coefficient ;
        newterm->exponent = exponent;
        newterm->next = nullptr;

        // if the list is empty
        if(start == nullptr){
            start=newterm;
            Last = newterm ;
            Last->next = nullptr;
        }else{ // if the list is not empty

            Term* Loc = start ;
            Term* Ploc = nullptr ;

            //sreaching where to put the new term 
            while(Loc != nullptr  && exponent<Loc->exponent ){
                Ploc = Loc;
                Loc=Loc->next ;
            }


            if(Loc != nullptr && Loc->exponent == exponent ){
                 Loc->coefficient += coefficient ;
                    //if coefficinet after adding = 0 then delte the node 
                    if (Loc->coefficient == 0) {
                    if (Ploc != nullptr)
                        Ploc->next = Loc->next;
                    else
                        start = Loc->next; // deleting first node
                    delete Loc;
                    Loc = nullptr ;
                                }
                    // if we are adding the coefficients i am deleteing the newterm node which i created 
                    delete newterm ;
                    return ;

            }
            //inserting at start
            else if (Ploc == nullptr) { 
                newterm->next = start;
                start = newterm;
                return ;
            }
            // IF lOC == NULLPTR and Ploc != nullptr then inserting at end 
            else if(Loc == nullptr && Ploc != nullptr ){
                Ploc->next = newterm;
                newterm->next = nullptr;
                Last = newterm;
                return ;
            }
            // else adding at position
            else{  
                Ploc->next = newterm ;
                newterm->next = Loc ;
                Ploc = newterm ;
                
            }

        }
    }; 



    // coverting to String 
    string  toString() const {

        string poly ;
        if(start == nullptr && Last == nullptr){
            cout<<"Empty List, no Polynomial printable";
            return "" ;

        }else{ Term* Loc = start ;
            while(Loc != nullptr){
                
                if(Loc == start && Loc->coefficient <0) poly.append("-");
                else if(Loc != start && Loc->coefficient < 0) poly.append("-");
                else if (Loc != start && Loc->coefficient>0) poly.append("+");
                //turnary opertaor
                poly.append((abs(Loc->coefficient) == 1 && Loc->exponent != 0) ? "" : to_string(abs(Loc->coefficient)));

                // handle exponent printing
                if (Loc->exponent > 1)
                    poly.append("x^" + to_string(Loc->exponent));
                 else if (Loc->exponent == 1)
                    poly.append("x");
               

                Loc = Loc->next ;
            }return poly;

        }

    }


    Polynomial* add(const Polynomial& other) const override{
        const PolynomialList* derivedPtr = dynamic_cast<const PolynomialList*>(&other);
        //creating a new list to be returned
        PolynomialList* newList = new PolynomialList();

        Term * ptr1 = derivedPtr->start ;
        Term * ptr2 =  this->start;

       
        int coefficient ;
        int exponent;

        while(ptr1 != nullptr && ptr2 != nullptr){

            if(ptr1->exponent>ptr2->exponent){
                newList->insertTerm(ptr1->coefficient,ptr1->exponent);
                ptr1 = ptr1->next;
            }else if (ptr1->exponent<ptr2->exponent){
                newList->insertTerm(ptr2->coefficient,ptr2->exponent);
                ptr2 = ptr2->next;
            }else { // same exponent
            int sumCoeff = ptr1->coefficient + ptr2->coefficient;
            if (sumCoeff != 0) {
                newList->insertTerm(sumCoeff, ptr1->exponent);
            }
            ptr1 = ptr1->next;
            ptr2 = ptr2->next;
        }}
            

        // Add remaining terms
        while(ptr1 != nullptr) {
            newList->insertTerm(ptr1->coefficient, ptr1->exponent);
            ptr1 = ptr1->next;
        }
        while (ptr2 != nullptr) {
            newList->insertTerm(ptr2->coefficient, ptr2->exponent);
            ptr2 = ptr2->next;
        }

        

        return newList ;


    }


    Polynomial* multiply(const Polynomial& other) const override{
    const PolynomialList* derivedPtr = dynamic_cast<const PolynomialList*>(&other);

    if (!derivedPtr) {
        cout << "Error: Cannot multiply non-PolynomialList object.\n";
        return nullptr;
    }

    PolynomialList* result = new PolynomialList();

    for (Term* ptr1 = this->start; ptr1 != nullptr; ptr1 = ptr1->next) {
        for (Term* ptr2 = derivedPtr->start; ptr2 != nullptr; ptr2 = ptr2->next) {
            int coeff = ptr1->coefficient * ptr2->coefficient;
            int exp = ptr1->exponent + ptr2->exponent;
            result->insertTerm(coeff, exp);
        }
    }

    return result; // slicing occurs, base-class object returned
}


    Polynomial* derivative() const override{
        PolynomialList* newList = new PolynomialList();

        for (Term* ptr = this->start; ptr != nullptr; ptr = ptr->next) {
            if (ptr->exponent != 0) { // derivative of constant is 0
                int coeff = ptr->coefficient * ptr->exponent;
                int exp = ptr->exponent - 1;
                newList->insertTerm(coeff, exp);
            }
        }

        return newList; // slicing occurs, base-class object returned
    }

};

//main function

int main(){

    PolynomialList P1 ;
    P1.insertTerm(3,2);
    P1.insertTerm(4,2);
    P1.insertTerm(1,3);
    string one = P1.toString();
    cout<<"First Polynomial : " << one<<"\n";

    PolynomialList P2 ;
    P2.insertTerm(3,2);
    P2.insertTerm(5,2);
    P2.insertTerm(2,3);
    string two  = P2.toString();
    cout<<"Second Polynomial : " <<two<<"\n";

    Polynomial* P3 = P2.add(P1) ;
    Polynomial* P4 =P2.derivative();

    PolynomialList* p3List = dynamic_cast<PolynomialList*>(P3);
    PolynomialList* p4List = dynamic_cast<PolynomialList*>(P4);

     if(p4List != nullptr){
        string four = p4List->toString();
        cout<<"Darivate of P2 : " << four<<"\n";


    }

    if(p3List != nullptr){
        string three = p3List->toString();
        cout<<"After adding P1 and P2 , P3 : "<<three<<"\n";


    }//delete P3 ;


}