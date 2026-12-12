// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_GUI_LOAD
#define FORMIT_GUI_LOAD 1
#include <QWidget>

#include <constant.h>
#include <formit.h>
#include <gui.h>

#ifndef __cplusplus
#error This is a cpp header
#endif

typedef struct LoadingBarContext LoadingBarContext;

struct LoadingBarObject
{
    QString CurrentText;
    int     CurrentIndex, MaxIndex;
    int     Sequence;

    const char *FontColor, *FrontColor, *BackColor;
};

struct LoadingBarContext
{
    QString                   WinTitle;
    QList<LoadingBarObject *> Bar;
};

namespace Formit::Gui::Load
{
    class FormitSplashScreen;
}

class Formit::Gui::Load::FormitSplashScreen : public QWidget, public FormitGuiComponent
{
    Q_OBJECT

public:
    explicit FormitSplashScreen(FormitInstance *Application);
    void     Load();
    void     StartLoadInBackground();

protected:
    void paintEvent(QPaintEvent *Event) override;

private:
    LoadingBarContext *Context;

    void RenderStatusBar(int BarId, QPainter &Painter) const;
    void UpdateStatusBar(int BarId, int CurrentIndex, int MaxIndex, const QString &Text) const;
};
#endif