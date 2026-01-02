#include "registerController.h"
#include "pPack/GUICreator.h"
#include "pPack/vector.h"
#include "pPack/windowManager.h"


using namespace ::pPack;
using namespace ::pPack::gui_creator;
using namespace ::pPack::vector;
using namespace ::pPack::window_manager;



namespace {

struct ItemSave {
  std::string name;
  double price;
  int number;
};


Window* window = nullptr;
GUIElement* cartElement = nullptr;
GUIElement* confirmElement = nullptr;
GUIElement* cashCardElement = nullptr;
GUIElement* cardAsk = nullptr;
GUIElement* cardWarn = nullptr;

ItemSave items[] = {{"Cheese Taco", 1.09, -1}, {"Bean Taco", 0.99, -1}, {"Taco", 1.99, -1}};
std::vector<ItemSave> cart = std::vector<ItemSave>();



void DisplayReceipt(int i);
int AddReceipt(bool card);
double SumCart();

void ClearCart();

void DarkenObj(GUIElement* obj);
void ResetObj(GUIElement* obj);
void AddItem(GUIElement* obj);
void ClearCartButton(GUIElement* obj);
void Confirm(GUIElement* obj);
void Cancel(GUIElement* obj);
void Cash(GUIElement* obj);
void Card(GUIElement* obj);
void Yes(GUIElement* obj);
void No(GUIElement* obj);
void DisplayReceipts(GUIElement* obj);

} // namespace


namespace taco_truck {
namespace register_controller {


void Open() {
  SetFunction("register", "darken", DarkenObj);
  SetFunction("register", "reset", ResetObj);
  SetFunction("register", "add", AddItem);
  SetFunction("register", "clear", ClearCartButton);
  SetFunction("register", "confirm", Confirm);
  SetFunction("register", "cancel", Cancel);
  SetFunction("register", "cash", Cash);
  SetFunction("register", "card", Card);
  SetFunction("register", "yes", Yes);
  SetFunction("register", "no", No);
  SetFunction("register", "displayReceipts", DisplayReceipts);


  SetUpdateFunction(Update);


  SetPage("register", "register.xml");
  OpenPage("register");


  window = Window::GetCurrentContext();


  cartElement = static_cast<GUIElement*>(GetObjectByID("cart"));
  confirmElement = static_cast<GUIElement*>(GetObjectByID("confirm"));
  cashCardElement = static_cast<GUIElement*>(GetObjectByID("cashCard"));
  cardAsk = static_cast<GUIElement*>(GetObjectByID("cardAsk"));
  cardWarn = static_cast<GUIElement*>(GetObjectByID("cardWarn"));
}


void Update(double deltaTime) {
  if (window->GetInput(GLFW_KEY_W).pressed) {
    window->SetSize(320, 320);
  }


}




} // namespace register_controller
} // namespace taco_truck










namespace {



void DisplayReceipt(int i) {

}

int AddReceipt(bool card) {

  return 0;
}

double SumCart() {
  double i = 0;
  for (auto& obj : cart) {
    i += obj.price * obj.number;
  }
  return i;
}






void ClearCart() {
  cart.clear();
  cartElement->data.clear();
  confirmElement->data = "Confirm   (empty)";
  confirmElement->primaryColor = Vector4(0, 0.1, 0, 1.0);

  for (auto& item : items) {
    item.number = -1;
  }

  confirmElement->SetCurrent();
}




void DarkenObj(GUIElement* obj) {
  obj->primaryColor *= Vector4(0.8f, 0.8f, 0.8f, 1.0f);
}


void ResetObj(GUIElement* obj) {
  obj->Reset();
}


void AddItem(GUIElement* obj) {
  if (cashCardElement->enabled) {
    return;
  }

  int objId = atoi(obj->id.c_str());
  if (objId == 0) {
    return;
  }
  objId--;

  ItemSave& item = items[objId];

  if (item.number == -1) {
    cart.push_back({item.name, item.price, 1});
    item.number = cart.size() - 1;
  } else {
    cart[item.number].number++;
  }

  cartElement->data.clear();

  for (auto& cartItem : cart) {
    cartElement->data += std::format("{}x {: <12} :   ${:.2f}\n", cartItem.number, cartItem.name, cartItem.price * cartItem.number);
  }

  confirmElement->data = std::format("Confirm   ${:.2f}", SumCart());
  confirmElement->primaryColor = Vector4(0, 0.4, 0.1, 1.0);

  confirmElement->SetCurrent();


  obj->Reset();
}


void ClearCartButton(GUIElement* obj) {
  if (cashCardElement->enabled) {
    return;
  }

  ClearCart();


  obj->Reset();
}


void Confirm(GUIElement* obj) {
  if (cashCardElement->enabled || cart.size() <= 0) {
    return;
  }

  cashCardElement->enabled = true;

  obj->Reset();
}


void Cancel(GUIElement* obj) {
  if (cardAsk->enabled) {
    return;
  }

  cashCardElement->enabled = false;


  obj->Reset();
}


void Cash(GUIElement* obj) {
  if (cardAsk->enabled) {
    return;
  }

  DisplayReceipt(AddReceipt(false));

  ClearCart();

  confirmElement->Reset();

  cashCardElement->enabled = false;


  obj->Reset();
}


void Card(GUIElement* obj) {
  if (cardAsk->enabled) {
    return;
  }

  cardAsk->enabled = true;

  double cartValue = SumCart();

  double charge = cartValue * 0.03;

  cardWarn->data = std::format("WARN CUSTOMER\n\nCard comes with 3% surcharge of ${:.2f} which brings your total to ${:.2f}", charge, cartValue + charge);

  obj->Reset();
}


void Yes(GUIElement* obj) {
  DisplayReceipt(AddReceipt(true));

  ClearCart();

  confirmElement->Reset();

  cashCardElement->enabled = false;
  cardAsk->enabled = false;


  obj->Reset();
}


void No(GUIElement* obj) {
  cashCardElement->enabled = false;
  cardAsk->enabled = false;


  obj->Reset();
}


// TODO Make this do something
void DisplayReceipts(GUIElement* obj) {

  obj->Reset();
}


} // namespace