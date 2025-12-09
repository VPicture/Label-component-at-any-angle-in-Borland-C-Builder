//---------------------------------------------------------------------------
#include <vcl.h>
#include <dos.h>                
#pragma hdrstop                          

#include "MyLabel.h"
#pragma package(smart_init)                   

//---------------------------------------------------------------------------
// ValidCtrCheck is used to assure that the components created do not have
// any pure virtual functions.
//
#define TEST
#define sm ShowMessage
bool fGotRect=0, fDrawn=0;   // Flags
HFONT NewFont, OldFont, hFont;  // Font Handles
int rWidth, rHeight;    // Rect width and height
RECT Rect, NewRect;     // Original and rotated Rects

static inline void ValidCtrCheck(TMyLabel *)
{
   new TMyLabel(NULL);
}
//---------------------------------------------------------------------------
// Constructor. Get dimensions of MyLabel to Rect and NewRect

__fastcall TMyLabel::TMyLabel(TComponent* Owner) : TLabel(Owner)
{  Rect.top = Top;                     // Get the Rect params
   Rect.bottom = Top + ClientHeight;
   Rect.left = Left;
   Rect.right = Left + ClientWidth;
   memcpy(&NewRect, &Rect, 4 * sizeof(LONG));   // Copy to NewRect
   // We will operate on NewRect, keeping Rect as the unrotated ersion.
}
//---------------------------------------------------------------------------
namespace Mylabel    // Register MyLabel under Samples in palette
{
   void __fastcall PACKAGE Register()
   {
       TComponentClass classes[1] = {__classid(TMyLabel)};
       RegisterComponents("Samples", classes, 0);
   }
}
//---------------------------------------------------------------------------
void __fastcall TMyLabel::SetAngle(int value)
{  // Check for TrueType font
   HFONT hFont = (HFONT)Font->Handle;  // Current MyLabel font
   if (! IsTrueType(hFont))   // If not TrueType
   {  String s = "The current font is " + Font->Name + " and it is not a TrueType font.";
      s += " Please select a TrueType font like Times New Roman.";
      ShowMessage(s);   // Tell user
      return;           // and quit so a TrueType font can be chosen
   }
   if (FAngle != value) // If not old angle
   {  FAngle = value;      // Set new angle
      AutoSize = 1;        // Autosize the label
      AdjustBounds();      // Resize the label to fit the Caption
      Invalidate();        // Draw the rotated label.
   }
}
//---------------------------------------------------------------------------
// Check if hfont is a TrueTypr font

bool TMyLabel::IsTrueType(HFONT hFont)
{  TEXTMETRIC tm;
   BYTE pf;
   bool IsTT = 0;

   HDC hdc = GetDC(0);  // Make a device context
   HFONT hOldFont = (HFONT)SelectObject(hdc, hFont); // Select hFont into hdc
// Get the text metrics
   GetTextMetrics(hdc, &tm);
   pf = tm.tmPitchAndFamily & 0xF;  // Get lower 4 bits
   pf &= TMPF_TRUETYPE;
   if (pf)
      IsTT = 1;
   SelectObject(hdc, hOldFont);
   ReleaseDC(0, hdc);
   return IsTT;
}
//---------------------------------------------------------------------------
// Adjust the Left, Top, Width and Height of the label to fit the rotated label

RECT TMyLabel::GetRotatedRect(RECT NewRect, int Angle, String Txt)
{  HDC DC;
   SIZE Size;
   HFONT savFont;
   int x, y, w, h;
   char cStr[255];

   strcpy(cStr, Txt.c_str());    // Copy String to std::string
   DC = GetDC(0);                // Create a device context
   // Select font to DC, and save font being replaced
   savFont = SelectObject(DC, Font->Handle);
   // Get width and height of txt to Size struct
   GetTextExtentPoint32(DC, cStr, strlen(cStr), &Size);
   SelectObject(DC, savFont);	   // Select the previous font
   ReleaseDC(0, DC);					// Release the device context

   w = Size.cx;                  // Get width of Caption
   h = Size.cy;                  // Get height of Caption
   while (Angle > 360)           // Make angle in range 0-360
      Angle -= 360;
   while (Angle < -360)
      Angle += 360;
   if (Angle < 0)                // Make Anglr positive
      Angle = 360 + Angle;
   rad = Angle * 3.1416 / 180;   // Angle in radians
// Use sin(a-b) and cos(a-b) formulas to get values, where b = 0, 90, 180, 270
   if (Angle <= 90)  				// First Quadrant 0-90 degrees
   {  x = 0;                     // Left doen't change
      y = (int)(w * sin(rad));   // Top
      rWidth = (int)((w * cos(rad)) + (h * sin(rad)));
  	   rHeight = (int)((w * sin(rad)) + (h * cos(rad)));
   }
   else if (Angle <= 180)  		// Second Quadrant 90-180
   {  x = (int)(w * -cos(rad));                    // Left
      y = (int)((w * sin(rad)) - (h * cos(rad)));  // Top
      rWidth = (int)((h * sin(rad)) - (w * cos(rad)));
      rHeight = (int)((w * sin(rad)) - (h * cos(rad)));
   }
   else if (Angle <= 270)  		// Third Quadrant 180-270
   {  x = (int)((-w * cos(rad)) - (h * sin(rad))); // Left
      y = (int)(-h *cos(rad));                     // Top
      rWidth = (int)((-w * cos(rad)) - (h * sin(rad)));
      rHeight = (int)((-w * sin(rad)) - (h * cos(rad)));
   }
   else if (Angle<=360)   			// Fourth Quadrant 270-360
   {  x = (int)(-h * sin(rad));  // Left
      y = 0;                     // Top doesn't change
  	   rWidth = (int)((w * cos(rad)) - (h * sin(rad)));
	   rHeight = (int)((h * cos(rad)) - (w * sin(rad)));
   }
   NewRect.top = y;           // New Top
   NewRect.left = x;          // New Left
   return NewRect;  // We now have Top, Left, Height, and Width of NewRect
}
//---------------------------------------------------------------------------
//Here Canvas is the MyLabel canvas. Rotate MyLabel.

bool TMyLabel::DrawRotated(RECT NewRect, String Txt)
{  LOGFONT lf;             // Get LOGFONT structure to memoy
   // Get the rotated label rect
   NewRect = GetRotatedRect(NewRect, FAngle, Txt);   // Get size of NewRet
// Apply to Mylabel
   ClientWidth = rWidth;      // Set Client width and height
   ClientHeight = rHeight;
   Transparent = 1;           // Make everything except Caption transparent
   
   int n = GetObject(Font->Handle, sizeof(lf), &lf); // Load font into LOGFONT
   if (n == 0)
   {  sm("Failed to load Font into LOGFONT structure");
      return 0;                 // Return fail
   }
   lf.lfEscapement = (LONG)(FAngle*10);  // Change Font angle in LOGFONT
   NewFont = CreateFontIndirect(&lf);    // Create a new font at the angle
   if (NewFont == NULL)
   {  sm("Failed to create the new rotated font");
      return 0;                 // Return fail
   }
// Canvas->Handle is a device context so it can be used in SelectObject
   OldFont = SelectObject(Canvas->Handle, NewFont); // Select new rotated font
   if (OldFont == NULL)
   {  sm("Failed to select the new rotated font");
      return 0;                 // Return fail
   }
   Canvas->TextOut(NewRect.left, NewRect.top, Caption);  // Draw at angle
   NewFont = SelectObject(Canvas->Handle, OldFont);      // Select the old font
   if (NewFont == NULL)
      ShowMessage("Falied to select old font");
   DeleteObject(NewFont);       // Delete the new font
   return 1;                    // Return success
}
//--------------------------------------------------------------------------
// We paint the rotated label. We start with a non-rotated MyLabel 

void __fastcall TMyLabel::Paint(void)
{
   memcpy(&NewRect, &Rect, 4 * sizeof(LONG));   // Start with unrotated label
   bool b = DrawRotated(NewRect, Caption);      // Draw label at at an angle
   if (! b)
      sm("Failed to draw rotated label");
}
//---------------------------------------------------------------------------











