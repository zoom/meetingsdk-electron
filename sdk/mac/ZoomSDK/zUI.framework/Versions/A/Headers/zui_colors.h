#ifndef ZUI_COLORS_H
#define ZUI_COLORS_H

#include "zui_api.h"

namespace zui
{
  extern ZUI_API const char* colorBlack;
  extern ZUI_API const char* colorWhite;
  extern ZUI_API const char* colorRed;
  extern ZUI_API const char* colorGreen;
  extern ZUI_API const char* colorBlue;
  extern ZUI_API const char* colorYellow;
  extern ZUI_API const char* colorGray;

  extern ZUI_API const char* iconColorRed;
  extern ZUI_API const char* iconColorYellow;
  extern ZUI_API const char* iconColorGreen;

  extern ZUI_API const char* fillDefault;
  extern ZUI_API const char* fillColorRed;
  extern ZUI_API const char* fillColorBlue;

  extern ZUI_API const char* strokeColorRed;
  extern ZUI_API const char* strokeColorYellow;
  extern ZUI_API const char* strokeColorGreen;

  extern ZUI_API const char* textNeutral;
  extern ZUI_API const char* textStrongNeutral;
  extern ZUI_API const char* textStrongerNeutral;
  extern ZUI_API const char* textStrongError;
  extern ZUI_API const char* textPrimary;
  extern ZUI_API const char* textStrongPrimary;
  extern ZUI_API const char* textError;
  extern ZUI_API const char* textSupplementary1;

  extern ZUI_API const char* borderNeutral;
  extern ZUI_API const char* borderSubtleNeutral;
  extern ZUI_API const char* borderStrongNeutral;
  extern ZUI_API const char* borderSubtlePrimary;
  extern ZUI_API const char* borderSubtleError;

  extern ZUI_API const char* fillSubtlerNeutral;
  extern ZUI_API const char* fillSubtlerPrimary;
  extern ZUI_API const char* fillSubtlerWarning;
  extern ZUI_API const char* fillSubtlerError;
  extern ZUI_API const char* fillWarning;
  extern ZUI_API const char* fillPrimary;
  extern ZUI_API const char* fillGlobalPrimary;

  extern ZUI_API const char* fillSubtleNeutral;
  extern ZUI_API const char* stateSubtleNeutralHover;
  extern ZUI_API const char* stateSubtleNeutralPress;
  extern ZUI_API const char* stateSubtlePrimaryPress;

  extern ZUI_API const char* fillContraryStrongTransparent;
  extern ZUI_API const char* fillContrarySubtleTransparent;
  extern ZUI_API const char* fillContrarySubtlerTransparent;
  extern ZUI_API const char* fillContraryTransparent;

  extern ZUI_API const char* inverseGlobalDefault;
  extern ZUI_API const char* bgDefault;
  extern ZUI_API const char* bgDarkerNeutral;
  extern ZUI_API const char* inverseNeutral;
  extern ZUI_API const char* statusDataVizGold40;

  extern ZUI_API const char* iconNeutral;

  extern ZUI_API const char* stateGlobalDarkTransparentPress;
  extern ZUI_API const char* highlightBackground;

  // Zoomkit color tokens. Values are token paths resolved by the active theme.
  namespace zoomkit
  {
    extern ZUI_API const char* backgroundDefault;  // "Background/default"
    extern ZUI_API const char* backgroundChrome;  // "Background/chrome"
    extern ZUI_API const char* fillNeutralWeakestDefault;  // "Fill/neutral-weakest (default)"
    extern ZUI_API const char* fillNeutralWeak;  // "Fill/neutral-weak"
    extern ZUI_API const char* fillNeutral;  // "Fill/neutral"
    extern ZUI_API const char* fillNeutralStrong;  // "Fill/neutral-strong"
    extern ZUI_API const char* fillNeutralStronger;  // "Fill/neutral-stronger"
    extern ZUI_API const char* textNeutral;  // "Text/neutral"
    extern ZUI_API const char* textNeutralStrong;  // "Text/neutral-strong"
    extern ZUI_API const char* textNeutralStronger;  // "Text/neutral-stronger"
    extern ZUI_API const char* textNeutralStrongerFixed;  // "Text/neutral-stronger-fixed"
    extern ZUI_API const char* borderNeutralWeak;  // "Border/neutral-weak"
    extern ZUI_API const char* borderNeutral;  // "Border/neutral"
    extern ZUI_API const char* borderNeutralStrong;  // "Border/neutral-strong"
    extern ZUI_API const char* borderNeutralStronger;  // "Border/neutral-stronger"
    extern ZUI_API const char* iconNeutral;  // "Icon/neutral"
    extern ZUI_API const char* iconNeutralStrong;  // "Icon/neutral-strong"
    extern ZUI_API const char* iconNeutralStronger;  // "Icon/neutral-stronger"
    extern ZUI_API const char* iconAccent;  // "Icon/accent"
    extern ZUI_API const char* iconInformative;  // "Icon/informative"
    extern ZUI_API const char* iconError;  // "Icon/error"
    extern ZUI_API const char* iconWarning;  // "Icon/warning"
    extern ZUI_API const char* iconSuccess;  // "Icon/success"
    extern ZUI_API const char* inverseDefault;  // "Inverse/default"
    extern ZUI_API const char* inverseDefaultFixed;  // "Inverse/default-fixed"
    extern ZUI_API const char* inverseNeutral;  // "Inverse/neutral"
    extern ZUI_API const char* accentWeakest;  // "Accent/weakest"
    extern ZUI_API const char* accentWeaker;  // "Accent/weaker"
    extern ZUI_API const char* accentWeak;  // "Accent/weak"
    extern ZUI_API const char* accentDefault;  // "Accent/default"
    extern ZUI_API const char* accentDefaultFixed;  // "Accent/default-fixed"
    extern ZUI_API const char* accentStrong;  // "Accent/strong"
    extern ZUI_API const char* accentStronger;  // "Accent/stronger"
    extern ZUI_API const char* successWeakest;  // "Success/weakest"
    extern ZUI_API const char* successWeaker;  // "Success/weaker"
    extern ZUI_API const char* successWeak;  // "Success/weak"
    extern ZUI_API const char* successDefault;  // "Success/default"
    extern ZUI_API const char* successStrong;  // "Success/strong"
    extern ZUI_API const char* successStronger;  // "Success/stronger"
    extern ZUI_API const char* warningWeakest;  // "Warning/weakest"
    extern ZUI_API const char* warningWeaker;  // "Warning/weaker"
    extern ZUI_API const char* warningWeak;  // "Warning/weak"
    extern ZUI_API const char* warningDefault;  // "Warning/default"
    extern ZUI_API const char* warningStrong;  // "Warning/strong"
    extern ZUI_API const char* warningStronger;  // "Warning/stronger"
    extern ZUI_API const char* informativeWeakest;  // "Informative/weakest"
    extern ZUI_API const char* informativeWeaker;  // "Informative/weaker"
    extern ZUI_API const char* informativeWeak;  // "Informative/weak"
    extern ZUI_API const char* informativeDefault;  // "Informative/default"
    extern ZUI_API const char* informativeDefaultFixed;  // "Informative/default-fixed"
    extern ZUI_API const char* informativeStrong;  // "Informative/strong"
    extern ZUI_API const char* informativeStronger;  // "Informative/stronger"
    extern ZUI_API const char* errorWeakest;  // "Error/weakest"
    extern ZUI_API const char* errorWeaker;  // "Error/weaker"
    extern ZUI_API const char* errorWeak;  // "Error/weak"
    extern ZUI_API const char* errorDefault;  // "Error/default"
    extern ZUI_API const char* errorDefaultFixed;  // "Error/default-fixed"
    extern ZUI_API const char* errorStrong;  // "Error/strong"
    extern ZUI_API const char* errorStronger;  // "Error/stronger"
    extern ZUI_API const char* gray50;  // "Gray/50"
    extern ZUI_API const char* gray100;  // "Gray/100"
    extern ZUI_API const char* gray200;  // "Gray/200"
    extern ZUI_API const char* gray300;  // "Gray/300"
    extern ZUI_API const char* gray400;  // "Gray/400"
    extern ZUI_API const char* gray500;  // "Gray/500"
    extern ZUI_API const char* gray600;  // "Gray/600"
    extern ZUI_API const char* gray700;  // "Gray/700"
    extern ZUI_API const char* gray800;  // "Gray/800"
    extern ZUI_API const char* gray900;  // "Gray/900"
    extern ZUI_API const char* blue50;  // "Blue/50"
    extern ZUI_API const char* blue100;  // "Blue/100"
    extern ZUI_API const char* blue200;  // "Blue/200"
    extern ZUI_API const char* blue300;  // "Blue/300"
    extern ZUI_API const char* blue400;  // "Blue/400"
    extern ZUI_API const char* blue500;  // "Blue/500"
    extern ZUI_API const char* blue600;  // "Blue/600"
    extern ZUI_API const char* blue700;  // "Blue/700"
    extern ZUI_API const char* blue800;  // "Blue/800"
    extern ZUI_API const char* blue900;  // "Blue/900"
    extern ZUI_API const char* teal50;  // "Teal/50"
    extern ZUI_API const char* teal100;  // "Teal/100"
    extern ZUI_API const char* teal200;  // "Teal/200"
    extern ZUI_API const char* teal300;  // "Teal/300"
    extern ZUI_API const char* teal400;  // "Teal/400"
    extern ZUI_API const char* teal500;  // "Teal/500"
    extern ZUI_API const char* teal600;  // "Teal/600"
    extern ZUI_API const char* teal700;  // "Teal/700"
    extern ZUI_API const char* teal800;  // "Teal/800"
    extern ZUI_API const char* teal900;  // "Teal/900"
    extern ZUI_API const char* orange50;  // "Orange/50"
    extern ZUI_API const char* orange100;  // "Orange/100"
    extern ZUI_API const char* orange200;  // "Orange/200"
    extern ZUI_API const char* orange300;  // "Orange/300"
    extern ZUI_API const char* orange400;  // "Orange/400"
    extern ZUI_API const char* orange500;  // "Orange/500"
    extern ZUI_API const char* orange600;  // "Orange/600"
    extern ZUI_API const char* orange700;  // "Orange/700"
    extern ZUI_API const char* orange800;  // "Orange/800"
    extern ZUI_API const char* orange900;  // "Orange/900"
    extern ZUI_API const char* yellow50;  // "Yellow/50"
    extern ZUI_API const char* yellow100;  // "Yellow/100"
    extern ZUI_API const char* yellow200;  // "Yellow/200"
    extern ZUI_API const char* yellow300;  // "Yellow/300"
    extern ZUI_API const char* yellow400;  // "Yellow/400"
    extern ZUI_API const char* yellow500;  // "Yellow/500"
    extern ZUI_API const char* yellow600;  // "Yellow/600"
    extern ZUI_API const char* yellow700;  // "Yellow/700"
    extern ZUI_API const char* yellow800;  // "Yellow/800"
    extern ZUI_API const char* yellow900;  // "Yellow/900"
    extern ZUI_API const char* red50;  // "Red/50"
    extern ZUI_API const char* red100;  // "Red/100"
    extern ZUI_API const char* red200;  // "Red/200"
    extern ZUI_API const char* red300;  // "Red/300"
    extern ZUI_API const char* red400;  // "Red/400"
    extern ZUI_API const char* red500;  // "Red/500"
    extern ZUI_API const char* red600;  // "Red/600"
    extern ZUI_API const char* red700;  // "Red/700"
    extern ZUI_API const char* red800;  // "Red/800"
    extern ZUI_API const char* red900;  // "Red/900"
    extern ZUI_API const char* green50;  // "Green/50"
    extern ZUI_API const char* green100;  // "Green/100"
    extern ZUI_API const char* green200;  // "Green/200"
    extern ZUI_API const char* green300;  // "Green/300"
    extern ZUI_API const char* green400;  // "Green/400"
    extern ZUI_API const char* green500;  // "Green/500"
    extern ZUI_API const char* green600;  // "Green/600"
    extern ZUI_API const char* green700;  // "Green/700"
    extern ZUI_API const char* green800;  // "Green/800"
    extern ZUI_API const char* green900;  // "Green/900"
    extern ZUI_API const char* purple50;  // "Purple/50"
    extern ZUI_API const char* purple100;  // "Purple/100"
    extern ZUI_API const char* purple200;  // "Purple/200"
    extern ZUI_API const char* purple300;  // "Purple/300"
    extern ZUI_API const char* purple400;  // "Purple/400"
    extern ZUI_API const char* purple500;  // "Purple/500"
    extern ZUI_API const char* purple600;  // "Purple/600"
    extern ZUI_API const char* purple700;  // "Purple/700"
    extern ZUI_API const char* purple800;  // "Purple/800"
    extern ZUI_API const char* purple900;  // "Purple/900"
    extern ZUI_API const char* magenta50;  // "Magenta/50"
    extern ZUI_API const char* magenta100;  // "Magenta/100"
    extern ZUI_API const char* magenta200;  // "Magenta/200"
    extern ZUI_API const char* magenta300;  // "Magenta/300"
    extern ZUI_API const char* magenta400;  // "Magenta/400"
    extern ZUI_API const char* magenta500;  // "Magenta/500"
    extern ZUI_API const char* magenta600;  // "Magenta/600"
    extern ZUI_API const char* magenta700;  // "Magenta/700"
    extern ZUI_API const char* magenta800;  // "Magenta/800"
    extern ZUI_API const char* magenta900;  // "Magenta/900"
    extern ZUI_API const char* componentInMeetingFillSpearmint;  // "Component/in-meeting-fill-spearmint"
    extern ZUI_API const char* componentInputFillDefault;  // "Component/Input/fill-default"
    extern ZUI_API const char* componentInputFillWhite;  // "Component/Input/fill-white"
    extern ZUI_API const char* stateDisable;  // "State/disable"
    extern ZUI_API const char* stateDisableWeak;  // "State/disable-weak"
    extern ZUI_API const char* stateDisableWeakest;  // "State/disable-weakest"
    extern ZUI_API const char* stateInactive;  // "State/inactive"
    extern ZUI_API const char* stateLightenHover;  // "State/Lighten/hover"
    extern ZUI_API const char* stateLightenHoverFixed;  // "State/Lighten/hover-fixed"
    extern ZUI_API const char* stateLightenPressed;  // "State/Lighten/pressed"
    extern ZUI_API const char* stateLightenPressedFixed;  // "State/Lighten/pressed-fixed"
    extern ZUI_API const char* stateDarkenHover;  // "State/Darken/hover"
    extern ZUI_API const char* stateDarkenHoverFixed;  // "State/Darken/hover-fixed"
    extern ZUI_API const char* stateDarkenPressed;  // "State/Darken/pressed"
    extern ZUI_API const char* stateDarkenPressedFixed;  // "State/Darken/pressed-fixed"
    extern ZUI_API const char* stateDestructiveHover;  // "State/Destructive/hover"
    extern ZUI_API const char* stateDestructivePressed;  // "State/Destructive/pressed"
    extern ZUI_API const char* stateDestructiveOrange200;  // "State/Destructive/orange-200"
    extern ZUI_API const char* stateDestructiveGreen200;  // "State/Destructive/green-200"
    extern ZUI_API const char* skrimDefault;  // "Skrim/default"
    extern ZUI_API const char* shadowDefault;  // "Shadow/default"
    extern ZUI_API const char* transparentWhiteHighest;  // "Transparent/White/highest"
    extern ZUI_API const char* transparentWhiteHigher;  // "Transparent/White/higher"
    extern ZUI_API const char* transparentWhiteHigh;  // "Transparent/White/high"
    extern ZUI_API const char* transparentWhiteLow;  // "Transparent/White/low"
    extern ZUI_API const char* transparentWhiteLower;  // "Transparent/White/lower"
    extern ZUI_API const char* transparentWhiteLowerFixed;  // "Transparent/White/lower-fixed"
    extern ZUI_API const char* transparentWhiteLowest;  // "Transparent/White/lowest"
    extern ZUI_API const char* transparentBlackHighest;  // "Transparent/Black/highest"
    extern ZUI_API const char* transparentBlackHigher;  // "Transparent/Black/higher"
    extern ZUI_API const char* transparentBlackHigh;  // "Transparent/Black/high"
    extern ZUI_API const char* transparentBlackLow;  // "Transparent/Black/low"
    extern ZUI_API const char* transparentBlackLower;  // "Transparent/Black/lower"
    extern ZUI_API const char* transparentBlackLowerFixed;  // "Transparent/Black/lower-fixed"
    extern ZUI_API const char* transparentBlackLowest;  // "Transparent/Black/lowest"
  }
  extern ZUI_API const char* customClearColor;
}

#endif
