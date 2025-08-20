#include<iostream>
#include<vector>
#include<chrono>

using namespace std;

enum class vehicletype {car,bike,truck};
enum class slotstatus {reserved,vacant};
enum class ticketstatus {active, done};

class vehicle{

    public:
    vehicletype type;
    string reg_number;
    

    vehicle(vehicletype vtype, string reg_num):type(vtype),reg_number(reg_num) {}
    
};

class ParkingSlot {
public:
    int slotNumber;
    vehicletype type;
    slotstatus status;

    ParkingSlot(int num, vehicletype t) : slotNumber(num), type(t), status(slotstatus::vacant) {}
};

class Ticket {
public:
    int ticketNumber;
    vehicle* Vehicle;   // which vehicle this ticket belongs to
    int charges;
    ParkingSlot* slot;
    ticketstatus status;
    chrono::system_clock::time_point inTime;
    chrono::system_clock::time_point exitTime;

    Ticket(int num, vehicle* v,ParkingSlot* s) : ticketNumber(num), Vehicle(v), charges(0), status(ticketstatus::active), slot(s) {

        inTime = chrono::system_clock::now();
    }
};

class parking{
    public:
    string Society;
    string tower;
    int capforCars,capforBikes,capforTrucks;
    vector<ParkingSlot> carslots,bikeslots,truckslots;

    parking(string societyname, string towername, int carcap,int bikecap, int truckcap):Society(societyname),tower(towername),capforBikes(bikecap), capforCars(carcap),capforTrucks(truckcap){

        for(int i=1; i<=capforCars; i++){
            carslots.push_back(ParkingSlot(i,vehicletype::car));
        }
        for(int i=1; i<=capforBikes; i++){
            bikeslots.push_back(ParkingSlot(i,vehicletype::bike));
        }
        for(int i=1; i<=capforTrucks; i++){
            truckslots.push_back(ParkingSlot(i,vehicletype::truck));
        }
    }

    

    Ticket* park(vehicle* v, int ticketid,ParkingSlot* s){
        vector<ParkingSlot> &slots = (v->type == vehicletype::car) ? carslots :
                                 (v->type == vehicletype::bike) ? bikeslots :
                                                                  truckslots;
        for(auto &slot:slots){
            if(slot.status == slotstatus::vacant && slot.type == v->type){
                slot.status = slotstatus::reserved;
                return new Ticket(ticketid,v,&slot);
            }
        }
        cout<<"No Parking Slot available"<<endl;
        return NULL;
    }


    void unpark(Ticket* t){
        t->status = ticketstatus::done;
        t->slot->status = slotstatus::vacant;

        t->exitTime = chrono::system_clock::now() ;

        auto duration = chrono::duration_cast<chrono::hours>(t->exitTime - t->inTime).count();


        int fees = duration * 30;

        cout<<"The charges for the parking are:"<< fees<<endl;
    }


    

};