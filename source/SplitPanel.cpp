#include "SplitPanel.h"



SplitPanel::SplitPanel(BRect R, char* name, BView* a, BView* o, BRect H, bool dir) 
:  BView(R, name, B_FOLLOW_ALL_SIDES , B_WILL_DRAW | B_FRAME_EVENTS)
{
  alpha = a;
  omega = o;

  way = dir;
  if (way == SPLIT_HORIZONTAL) {
       alpha->SetResizingMode( B_FOLLOW_LEFT_RIGHT);
       omega->SetResizingMode( B_FOLLOW_ALL_SIDES );
  }  
  else {
    alpha->SetResizingMode( B_FOLLOW_TOP_BOTTOM );
    omega->SetResizingMode( B_FOLLOW_ALL_SIDES );
  }  


  HotSpot.Set(H);
  AddChild(alpha);
  AddChild(omega);
  reshaping = false;
}

// fix this please. it's messy.
void SplitPanel::FrameResized(float x, float y) {
  float xdiff = x;
  float ydiff = y;

  if (way == SPLIT_VERTICAL) xdiff = 0; else ydiff = 0;

  BRect temp = HotSpot.RectAt(0);
  temp.bottom += ydiff;
  temp.right += xdiff;
  HotSpot.Set(temp);

  Draw(Bounds());
}

void SplitPanel::MouseDown( BPoint a) {
  if (HotSpot.Contains(a)) {
   SetMouseEventMask(B_POINTER_EVENTS);
   reshaping = true;
   mousePoint = a;
  }
}


void SplitPanel::MouseUp( BPoint a) {  if (reshaping) reshaping = false;}

void SplitPanel::MouseMoved( BPoint a, uint32 transit, const BMessage *) {
  if (reshaping) {
    float xdiff = a.x - mousePoint.x;
    float ydiff = a.y - mousePoint.y;
    if (xdiff == 0 && ydiff == 0) return;
    BRect temp = HotSpot.RectAt(0);

    omega->Hide();
    alpha->Hide();


    if (way == SPLIT_VERTICAL)  {
     if (alpha->Bounds().Width() + xdiff >= 0 &&
         omega->Bounds().Width() - xdiff > 0) {
       alpha->ResizeBy( xdiff, 0 );
       omega->MoveBy( xdiff, 0);
       omega->ResizeBy( -xdiff, 0 );
       temp.left += xdiff;
       temp.right += xdiff;
     }  
    } else {
     if ( alpha->Bounds().Height() + ydiff - temp.Height() > 0 &&
          omega->Bounds().Height() - ydiff > 0 ) {
        alpha->ResizeBy( 0,ydiff);
        omega->MoveBy( 0,ydiff);
        omega->ResizeBy( 0,-ydiff );
        temp.top += ydiff;
        temp.bottom += ydiff;
      }
    }


    omega->Show();
    alpha->Show();

   HotSpot.Set(temp);
   mousePoint = a;
  }
}

/*void SplitPanel::Draw(BRect R) {

  BRect k = HotSpot.RectAt(0);
  
  BPoint a,b;
  
  if (way == SPLIT_VERTICAL) {
    a.Set(  k.left + k.Width()/2, k.top );
    b.Set(  k.left + k.Width()/2, k.bottom );
  } else {
    a.Set(  k.left  , k.top + k.Height()/2);
    b.Set(  k.right , k.top + k.Height()/2 );
  }

  rgb_color col = ViewColor();
  col.red -= 30;
  col.green -= 30;
  col.blue -= 30;
  SetHighColor(col);

  StrokeLine(a,b);

}*/