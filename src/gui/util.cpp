// Code written by Fom477
// Copyright Fom477 2026

#include <gui.h>
#include <gui/util.h>

Formit::Gui::FormitGuiComponent::FormitGuiComponent(FormitInstance *Application) : ApplicationInstance(Application)
{
}

void Formit::Gui::FormitGuiComponent::PrintLog(const int Level, const QString &Message) const
{
    Log(this->ApplicationInstance->Logger, Level, Message.toUtf8());
}

Formit::Gui::Util::FormitAssetsComponent::FormitAssetsComponent(FormitInstance *Application, Assets *Asset, QWidget *Parent) : QWidget(Parent), FormitGuiComponent(Application), Asset(Asset)
{
}

void Formit::Gui::Util::FormitAssetsComponent::paintEvent(QPaintEvent *event)
{

}