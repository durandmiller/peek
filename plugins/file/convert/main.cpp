#include <String.h>
#include <stdio.h>
#include "ConvertBox.h"

extern "C" long int init(int32 i, BString *path, BList *refList);
extern "C" long int identify(BString *name, BString *category);
extern "C" bool clean();

long int identify(BString* name, BString *category) {
      name->SetTo("Convert");
      category->SetTo("");
      return 0;
}

ConvertBox *window;

long int init(int32 i, BString *path, BList *refList) {
  window = (new ConvertBox(i, BRect(50,50,400,400), path, refList ));
  window->Show();
  return 0;
}

bool clean() {
  window->Lock();
  window->Quit();
  return true;
}
