#include <iostream>
#include "product.h"
#include "catalog.h"
#include "filerepository.h"
#include "CartItem.h"
#include "Cart.h"
#include "OrderItem.h"
#include"Order.h"
#include"Checkoutservice.h"
using namespace std;

int main()
{Product p(102,"Labtop","HP",25000,5,"15 inch");
cout<<"This is Device  Name-> "<<p.getName()<<endl;
cout<<"This is Device  Description-> "<<p.getDescription()<<endl;
if(p.setPrice(-150000)){
    cout<<" accepted"<<endl;
}
   else{
     cout<<"rejected! "<<endl;
   }
 cout<<p.getPrice()<<endl;
 if(p.setStock(2)){
     cout<<"accepted "<<endl;
 }
 else{
     cout<<"rejected!"<<endl;
   }
   cout<<p.getStock()<<endl;
try{
Product b(101,"PC1","Z",-15000,-3,"desc");
cout<<"Created"<<endl;

}
catch(const invalid_argument&x){
    cout<<"Error! "<<x.what()<<endl;

}
catalog c;
Product p1(1,"Labtop","HP",25000,5,"15 inch");
Product p2(2,"Mouse","Dell",200,4,"wirless");
cout<<c.addProduct(p1)<<endl;
cout<<c.addProduct(p2)<<endl;
Product*found=c.findID(2);
if(found!=nullptr){
    cout<<"Found-> "<<found->getName()<<endl;
}
else{
    cout<<"NOT Found! "<<endl;
}
cout<<c.deactiveProduct(111)<<endl;;
vector<Product>active=c.getactiveProduct();
for(int i=0;i<active.size();i++){
    cout<<active[i].getName()<<endl;
}


Filerepository savenamefiles("products.txt","order.txt","orderItem.txt");//لتخزين اسم الملفات
cout<<savenamefiles.saveproducts(c)<<endl;
vector<Product>load= savenamefiles.LoadingProduct();
for(int i=0;i<load.size();i++){
        cout<<load[i].getName()<<"-" <<load[i].getPrice()<<endl;
}


try{
CartItem a(2,3);
cout<<a.increasquantity(3)<<"->"<<a.getquantity()<<endl;
cout<<a.setquantity(-1)<<"->"<<a.getquantity()<<endl;
cout<<a.setquantity(10)<<"->"<<a.getquantity()<<endl;

cout<<"This is Product ID: "<<a.getProductID()<<endl;
CartItem t(1,0);

}
catch(const invalid_argument&e){
    cout<<"Error: "<<e.what()<<endl;
}
Cart mycart;
cout<<"AddProduct: "<<mycart.addproduct(2,2)<<endl;;
cout<<"AddProduct: "<<mycart.addproduct(3,4);
cout<<mycart.UpdateItems(2,6)<<endl;
cout<<mycart.UpdateItems(3,8)<<endl;
cout<<mycart.removeProduct(1)<<endl;
vector<CartItem> returnitems =mycart.getItems();
cout<<"returnitems "<<returnitems.size()<<endl;
for(int i=0;i<returnitems.size();i++){
    cout<<"returnitems"<<returnitems[i].getProductID()<<" X "
    <<returnitems[i].getquantity()<<endl;
}
mycart.Clear();
cout<<"Do Cart IsEmpty or not: "<<mycart.ISEmpty()<<endl;
cout<<"///////////////////////////////////////////"<<endl;
try{

OrderITem t(2,1,4,25.5,"Laptop");
cout<<"Item ID : "<<t.getOrderItemID()<<endl<<"Product ID: "<<t.getIDProduct()<<endl<<"Name: "<<t.getName()<<endl;
cout<<"Quantity: "<<t.getQuantity()<<endl<<"Price: "<<t.getPrice()<<endl<<"Total: "<<t.getTOtalLines()<<endl;
}
catch (const exception&e){
cout<<"UNEXPECTED ERROR:"<<e.what()<<endl;//علشان لو مش متوقعه اي خطا وطلع في غلط يمسك الخطا
}
try{

OrderITem t(-2,1,4,25.5,"pc1");
cout<<"FAIL:negative ID accepted"<<endl;

}catch(const invalid_argument&e){
cout<<"OK:"<<e.what()<<endl;
}
try{

OrderITem t(2,1,0,25.5,"pc1");
cout<<"FAIL:zero Quantity accepted"<<endl;

}catch(const invalid_argument&e){
cout<<"OK:"<<e.what()<<endl;
}
try{

OrderITem t(2,1,4,-25.5,"pc1");
cout<<"FAIL:negative price accepted"<<endl;

}catch(const invalid_argument&e){
cout<<"OK:"<<e.what()<<endl;
}
cout<<"///////////////////////////////////////////"<<endl;

OrderITem a(1,2,6,12.5,"lap");
OrderITem b(2,1,3,100.0,"Keyboard");
vector<OrderITem>items={a,b};
try{
    Order o(1,items,"2026-12-1","placed");
    cout<<"Order ID: "<<o.getOrderID()<<endl;
    cout<<"Created: "<<o.getCreated()<<endl;
    cout<<"Status: "<<o.getstatus()<<endl;
  cout<<"Items: "<<o.getitemsorder().size()<<endl;
  cout<<"Total: "<<o.getTotalamount()<<endl;
}
catch(const exception&o){
cout<<"UNEXPECTED ERROR:"<<o.what()<<endl;
}
try{
  Order o(0,items,"2026-12-1","placed");
cout<<"FAIL:zero ID accepted"<<endl;

}
catch(const invalid_argument&o){
cout<<"OK:"<<o.what()<<endl;

}
vector<OrderITem>empty;
try{
  Order o(1,empty,"2026-12-1","placed");
cout<<"FAIL:empty order accepted"<<endl;

}
catch(const invalid_argument&o){
cout<<"OK:"<<o.what()<<endl;

}

cout<<"///////////////////////////////////////////"<<endl;
catalog shop;
shop.addProduct(Product(1,"Labtop","HP",25000,5,"15 inch"));
shop.addProduct(Product(2,"Mouse","Dell",200,4,"wirless"));
Cart cart1;
cart1.addproduct(1,4);
cart1.addproduct(2,2);
Checkoutservice service(1,1);
try{
Order o=service.checkout(cart1,shop,"6-12-2026");
cout<<"order "<<o.getOrderID()<<"  "<<"Total= "<<o.getTotalamount()<<endl;
cout<<"Stock "<<shop.findID(1)->getStock()<<endl;
cout<<"Items: "<<o.getitemsorder()[0].getPrice()<<endl;
cout<<"X "<<o.getitemsorder()[0].getQuantity()<<endl;
Filerepository repo("products.txt","order.txt","orderItem.txt");
if(repo.saveOrder(o)){
    cout<<"Order Save"<<endl;
}
else{
    cout<<"Order not Save"<<endl;
}

vector<Order>loadorder=repo.LoadingOrder();
for(int i=0;i<loadorder.size();i++){
    cout<<loadorder[i].getOrderID()<<"/"<<loadorder[i].getCreated()<<"/"<<
    loadorder[i].getstatus()<<endl;
}
}
catch(const exception&e){
cout<<"Failed! "<<e.what()<<endl;}
try{
service.checkout(cart1,shop,"6-12-2026");
}
catch(const exception&e){
cout<<"Failed! "<<e.what()<<endl;
}
















    return 0;
}
