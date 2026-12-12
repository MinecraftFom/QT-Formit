// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_GUI
#define FORMIT_GUI 1

#include <formit.h>

namespace Formit::Gui
{
    class FormitGuiComponent;
}

class Formit::Gui::FormitGuiComponent
{
public:
    explicit FormitGuiComponent(FormitInstance *Application);

protected:
    FormitInstance *ApplicationInstance;
};

#endif