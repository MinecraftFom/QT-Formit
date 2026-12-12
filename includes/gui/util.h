// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_GUI_UTIL
#define FORMIT_GUI_UTIL 1

#include <QWidget>

#include <assets.h>

#ifndef __cplusplus
#error This is a cpp header
#endif

namespace Formit::Gui::Util
{
    class FormitAssetsComponent;
}

class Formit::Gui::Util::FormitAssetsComponent : public QWidget, public FormitGuiComponent
{
    Q_OBJECT

public:
    FormitAssetsComponent(FormitInstance *Application, Assets *Asset, int X, int Y, int Width, int Height, QWidget *Parent = nullptr);
    FormitAssetsComponent(FormitInstance *Application, Assets *Asset, QRect Rect, QWidget *Parent = nullptr);
    FormitAssetsComponent(FormitInstance *Application, Assets *Asset, const QRectF &Rect, QWidget *Parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Assets *Asset;
    QRectF &Rect;
};

#endif