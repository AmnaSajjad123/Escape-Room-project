
    //intermediate project:

    //small project 2


    #include <iostream>
    #include <vector>
    #include <string>
    #include <map>
    using namespace std;
   
    class Room{
        //variables: exists
        string roomName;
        string roomDescription;
        vector <string> RoomItems;
        //where he going after he exits the current room, pointer to go to address of the next item(room), vector to direct?
        map<string,Room*> exits; //directions mapped to connected rooms
    
        //public methods:
        public:
            Room(string RoomName, string RoomDescription){
                roomName=RoomName;
                roomDescription= RoomDescription;
            }

            string getName(){
                return roomName;
            };

            string getDescription(){

                return roomDescription;
            }

            vector <string> getItems(){
                return RoomItems;
            }

            void addItem(string item){
                //adds item to the room
                //parameter here is item
                RoomItems.push_back(item);

            };

            void removeItem(string item){
                //removes item from the room, use erase function
                for(int i=0; i<RoomItems.size();i++){
                    if(RoomItems[i]==item){
                        RoomItems.erase(RoomItems.begin()+i);
                        break;
                    };


                }

            };

            void addExit(string direction, Room* room){
                //adds exit in specified direction
                //two parameters here we need to use
                //adding a new exit to this room parameter 

                //general format for maps: mapName[key]= value;, key is the string value
                //need to set up these rooms in the main function
                exits[direction]=room;

                

            };

            Room* getExit(string direction){
                //returns room in that given direction, or null pointer if theres no room in that direction
                //getter method
                return exits[direction];

            };

            bool hasExit(string direction){
                //returns true if theres an exit in a specified direction;
                //parameter to use here is direction
                if(exits.count(direction)){
                    return true;
                }

                return false;
            };

            void displayRoom(){
                //prints room name, description,items present, available exits
                cout<<"The room name is "<<getName()<<endl;
                cout<<"The room description follows: "<<getDescription()<<endl;
                cout<<"Items present in the room are: ";
                    for(int i=0; i<RoomItems.size(); i++){
                        cout<<RoomItems[i];
                        
                        if(i!=RoomItems.size()-1){
                            cout<<",";
                        }
                    }
                    if(RoomItems.size()==0){
                        cout<<"There are no items in the room"<<endl;
                    }

            cout<<"The exits in the room are: ";
                for( auto&exit: exits){
                    cout<< exit.first; //direction 
                    cout<<" (leads to ";
                    cout<<exit.second->getName();
                    cout<<" )";




                };


            };

           


        

    };

    class Player{
        //what happens to the player throughout the game: he has a new name, his health updates, he picks up items, he moves between rooms
        //variables: exists
        public:
            string Playername; //this is a member variable
            vector <string> inventory;
            Room* currentRoom; //pointer to the current room they are in: connects to current room pointer
            int health;


    //methods: the actions in the game, picks up items, uses items, moves: behavior
        Player(string playerName, int startHealth){ 
            //parameters should be stored in member variables: ensures the parameters remain unchanged throughout the entire code when running: keeps it safe

            Playername=playerName;
            health=startHealth;
        };
        //public method that returns name of user;
            string getName(){
                return Playername;
            };

            //returns current health of player: public because it'll be effected by other methods so it should be publicly accesible 
            int getHealth(){
                return health;
            };

            void setHealth(int newHealth){
                //take a parameter and store it in a member variable
                health=newHealth;
            };

            vector<string> getInventory(){
                return inventory;
            };

            Room* getCurrentRoom(){
                //getters return the value of the member variable
            return currentRoom;

            };

            void setCurrentRoom(Room* room){

                //someone is giving a pointer to a room and you set that as the current room the player is in
                //updates the location of the player
                //parameter in this constructor
                currentRoom = room;

            };
            
            //adds item to inventory
            void addItem(string item){
                //add the item to end of the inventory vector
                inventory.push_back(item);
            };

            //checks if item that player is asking for exists
            bool hasItem(string item){

                for(int i=0;i<inventory.size();i++){
                    if(inventory[i]==item){
                        return true;
                    };
                      
                }

                return false;

            };

            void removeItem(string item){
                for(int i=0; i<inventory.size(); i++){

                    if(inventory[i]==item){
                        inventory.erase(inventory.begin()+i);
                         break;
                    }

                   

                }

                


            };

            //prints players name, health, current room, inventory
            void displayStatus(){
                cout<<"The players name is " <<getName()<<endl;
                cout<<"The players current health is "<<getHealth()<<endl;
                cout<<"The current room the player is in is "<<getCurrentRoom()->getName()<<endl;

                cout<<"The inventory currently holds: "<<endl;
                for(int i=0; i<inventory.size(); i++){
                    cout<<inventory[i];
                    
                    if(i!=inventory.size()-1){
                        cout<<",";
                    }
                    
                }
                if(inventory.size()==0){
                    cout<<"no items currently"<<endl;
                }

            };

        

    };

    
    class Item{

       string itemName;
       string itemDescription;
       int healthEffect; //effect on health from the item



       //public methods:
       public:
       Item(string ItemName, string ItemDescription, int HealthEffect){
        itemName=ItemName;
        itemDescription=ItemDescription;
        healthEffect=HealthEffect;

       }; //constructor
      
       string getItemName(){

        return itemName;
       };

       string getDescription(){

        return itemDescription;

       };

       int getHealthEffect(){

        return healthEffect;      
    };

        
    };

     


   int main(){

       Player Myplayer("Amna", 100); //Creates an object named Myplayer of Player class,using the Player constructor here, it needs to parameters as matched in its own class
      
       //The rooms: 4 rooms: kitchen, bedroom, bathroom, livingroom
        //items: (knives,spoons, forks), (socks, shirt,hairbrush), (toothbrush,shampoo,soap), (blanket, tv remote, book)
        //create room object and put the two required parameters
        Room Bedroom("Bedroom","Sleeping room");
        //theres two different ways to create an object: using dynamic allocation and using a simpler way
        Room Kitchen("Kitchen","Cooking and Eating room");
        Room Bathroom("Bathroom","Clean up room");
        Room LR("Living Room", "Chill area room");

        Myplayer.setCurrentRoom(&Bedroom);
         Myplayer.displayStatus();
        //rooms are built now need to create connections between the rooms, need to use exits

        Bathroom.addExit("north",&Bedroom);
        Bedroom.addExit("east",&LR);
        LR.addExit("south",&Kitchen);
        Kitchen.addExit("west",&Bathroom);
        
        //now need to update the inventory according to what items player picks up in each room
        //need to use RoomItems vector then items class
        
        //add item to roomitems vector
        Bedroom.addItem("socks");
        Bedroom.addItem("shirt");
        Bedroom.addItem("hairbrush");
        Bedroom.displayRoom();

        
        Myplayer.addItem("socks");
        Myplayer.addItem("shirt");
        Myplayer.addItem("hairbrush");


        //Use removeItem method to remove items from the room
        Bedroom.removeItem("socks");
        Bedroom.removeItem("shirt");
        Bedroom.removeItem("hairbrush");

        Kitchen.addItem("apple");
        Kitchen.addItem("chicken");
        Kitchen.addItem("steak");


        Myplayer.addItem("apple");
        Myplayer.addItem("chicken");
        Myplayer.addItem("steak");

        Kitchen.removeItem("apple");
        Kitchen.removeItem("chicken");
        Kitchen.removeItem("steak");
        Kitchen.displayRoom();


        Bathroom.addItem("healing potion");
        Bathroom.addItem("wound medicine");
        Bathroom.addItem("panadol");
        Bathroom.displayRoom();

        Myplayer.addItem("healing potion");
        Myplayer.addItem("wound medicine");
        Myplayer.addItem("panadol");

        Bathroom.removeItem("healing potion");
        Bathroom.removeItem("wound medicine");
        Bathroom.removeItem("panadol");

        LR.addItem("blanket");
        LR.addItem("tv remote");
        LR.addItem("book");
        LR.displayRoom();

        Myplayer.addItem("blanket");
        Myplayer.addItem("tv remote");
        Myplayer.addItem("book");

        LR.removeItem("blanket");
        LR.removeItem("tv remote");
        LR.removeItem("book");


    //now need to do health updates as a result of items
    Item socks("socks","Clothing Item",0);
    Item shirt("shirt","Clothing Item", 0);
    Item hairbrush("hairbrush","Accessory",0);

    Item apple("apple","Food Item",20);
    Item chicken("chicken","Food Item", 100);
    Item steak("steak","Food item",700);

    Item hp("healing potion", "medicine", 400);
    Item wm("wound medicine", "medicine", 500 );
    Item panadol("panadol","medecine",600);

    Item blanket("blanket","Couch Accessory",0);
    Item remote("remote","TV Accessory",0);
    Item book("book","Living Room Accessory",0);





   }

    
       
