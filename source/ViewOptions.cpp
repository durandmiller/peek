//    Peek, An Image Viewing Program for BeOS
//    Copyright (C) 2000 Durand Miller
//
//    This program is free software; you can redistribute it and/or modify
//    it under the terms of the GNU General Public License as published by
//    the Free Software Foundation, version 2.
//
//    This program is distributed in the hope that it will be useful,
//    but WITHOUT ANY WARRANTY; without even the implied warranty of
//    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//    GNU General Public License for more details.
//
//    You should have received a copy of the GNU General Public License
//    along with this program; if not, write to the Free Software
//    Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
//

#include "ViewOptions.h"


ViewOptions::ViewOptions(BRect r,char*name):
 BView(r,name,B_FOLLOW_ALL_SIDES,0) 
{
 BRect *box = new BRect(15,15,200,150); 

 BBox *tempBox = new BBox(*box,"slideBox");
 tempBox->SetLabel("Viewing Modes");       // viewing box

 box->Set(10,30,180,0);
 viewNormal = new BCheckBox(*box,"viewNormal","Normal",new BMessage(VIEW_MODE_NORMAL));
 tempBox->AddChild(viewNormal);
 box->Set(10,50,180,0);
 viewTiled = new BCheckBox(*box,"viewTiled","Tiled",new BMessage(VIEW_MODE_TILED));
 tempBox->AddChild(viewTiled);
 box->Set(10,70,180,0);
 viewStretched = new BCheckBox(*box,"viewStretch","Stretched to window",new BMessage(VIEW_MODE_STRETCH));
 tempBox->AddChild(viewStretched);
 box->Set(10,90,180,0);
 viewWindow = new BCheckBox(*box,"viewWindow","Window resized to image",new BMessage(VIEW_MODE_WINDOW));
 tempBox->AddChild(viewWindow);

 AddChild(tempBox);
            
 box->Set(205,15,430,150);   
 tempBox = new BBox(*box,"backgroundBox");       // background box
 tempBox->SetLabel("Peek Background");

 box->Set(10,30,180,0); 
 viewNoBackground = new BCheckBox(*box,"viewNoBackground","None",new BMessage(VIEW_MODE_NO_BACKGROUND));
 tempBox->AddChild(viewNoBackground);

 box->Set(10,50,180,0); 
 viewDefaultBackground = new BCheckBox(*box,"viewDefaultBackground","Default",new BMessage(VIEW_MODE_DEFAULT_BACKGROUND));
 tempBox->AddChild(viewDefaultBackground);

 box->Set(10,70,180,0); 
 viewChosenBackground = new BCheckBox(*box,"viewChosenBackground","User defined",new BMessage(VIEW_MODE_CHOSEN_BACKGROUND));
 tempBox->AddChild(viewChosenBackground);
 
 box->Set(10,90,160,0);
 viewBackgroundFileName = new BTextControl(*box,"viewBackgroundFileName","","",NULL);
 viewBackgroundFileName->SetDivider(0);
 viewBackgroundFileName->TextView()->MakeEditable(false);
 tempBox->AddChild(viewBackgroundFileName);

 box->Set(165,87,210,110);
 viewChooseBackgroundFile = new BButton(*box,"viewChooseBackgroundFile","Select",new BMessage(VIEW_MODE_CHOOSING_BACKGROUND));
 tempBox->AddChild(viewChooseBackgroundFile);
 
 AddChild(tempBox);          

 box->Set(10,280,100,0);
 viewFileList = new BCheckBox(*box,"viewFileList","Hide the file list",new BMessage(VIEW_MODE_FILE_LIST));
 AddChild(viewFileList);
 box->Set(10,300,100,0);
 viewFullScreen = new BCheckBox(*box,"viewFullScreen","Full Screen",new BMessage(VIEW_MODE_FULL_SCREEN));
 AddChild(viewFullScreen);

 delete box;
}

void ViewOptions::AttachedToWindow() {
 SetViewColor(Parent()->ViewColor());
 BView::AttachedToWindow();
}

void ViewOptions::Change(uint32 a) {
 if (a==VIEW_MODE_NORMAL) {
   viewNormal->SetValue(B_CONTROL_ON);
   viewTiled->SetValue(B_CONTROL_OFF);
   viewWindow->SetValue(B_CONTROL_OFF);
   viewStretched->SetValue(B_CONTROL_OFF);
 }
 if (a==VIEW_MODE_TILED) {
   viewNormal->SetValue(B_CONTROL_OFF);
   viewTiled->SetValue(B_CONTROL_ON);
   viewWindow->SetValue(B_CONTROL_OFF);
   viewStretched->SetValue(B_CONTROL_OFF);
 }
 if (a==VIEW_MODE_WINDOW) {
   viewNormal->SetValue(B_CONTROL_OFF);
   viewTiled->SetValue(B_CONTROL_OFF);
   viewWindow->SetValue(B_CONTROL_ON);
   viewStretched->SetValue(B_CONTROL_OFF);
 }
 if (a==VIEW_MODE_STRETCH) {
   viewNormal->SetValue(B_CONTROL_OFF);
   viewTiled->SetValue(B_CONTROL_OFF);
   viewWindow->SetValue(B_CONTROL_OFF);
   viewStretched->SetValue(B_CONTROL_ON);
 }

 //  BACKGROUND SECTION

 if (a==VIEW_MODE_DEFAULT_BACKGROUND) {
   viewChosenBackground->SetValue(B_CONTROL_OFF);
   viewNoBackground->SetValue(B_CONTROL_OFF);
   viewDefaultBackground->SetValue(B_CONTROL_ON);
 }
 if (a==VIEW_MODE_NO_BACKGROUND) {
   viewChosenBackground->SetValue(B_CONTROL_OFF);
   viewNoBackground->SetValue(B_CONTROL_ON);
   viewDefaultBackground->SetValue(B_CONTROL_OFF);
 }
 if (a==VIEW_MODE_CHOSEN_BACKGROUND) {
   viewChosenBackground->SetValue(B_CONTROL_ON);
   viewNoBackground->SetValue(B_CONTROL_OFF);
   viewDefaultBackground->SetValue(B_CONTROL_OFF);
 }


 if (a==VIEW_MODE_FULL_SCREEN) viewFullScreen->SetValue(B_CONTROL_ON);
 if (a==VIEW_MODE_FILE_LIST) viewFileList->SetValue(B_CONTROL_ON);


}

  //  Set the file name inside the little TextControl.  Once it has been done, we set up
  //  a BMessage to monitor any changes to it.
void ViewOptions::SetFileName(char* fileName) {
  viewBackgroundFileName->SetText(fileName);
  viewBackgroundFileName->SetModificationMessage(new BMessage(VIEW_MODE_CHOSEN_BACKGROUND));
}

char* ViewOptions::GetFileName() {
  return (char*)viewBackgroundFileName->Text();
}


// VIEWER WINDOW OPTIONS
