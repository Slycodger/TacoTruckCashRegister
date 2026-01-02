#include "pPack/GUICreator.h"
#include "pPack/windowManager.h"
#include <format>

#include "registerController.h"

using namespace ::pPack;
using namespace ::pPack::gui_creator;



int main() {
  StartAppInfo info = StartAppInfo();
  info.title = "Cash Register";

  if (!Start(info)) {
    std::cout << "Failed to start GUI\n";
    return 1;
  }
  
  taco_truck::register_controller::Open();

  Update();

  End();

  return 0;
}