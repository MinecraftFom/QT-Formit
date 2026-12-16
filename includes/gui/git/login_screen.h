// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_GUI_GIT_LOGIN
#define FORMIT_GUI_GIT_LOGIN 1
#include <QWidget>

#include <gui.h>

namespace Formit::Gui::Git::LoginScreen
{
    class FormitLoginScreen;
}

class Formit::Gui::Git::LoginScreen::FormitLoginScreen : public QWidget, public FormitGuiComponent
{
    Q_OBJECT

public:
    explicit FormitLoginScreen(FormitInstance *Instance, QWidget *Parent = nullptr);

protected:
    void mousePressEvent(QMouseEvent *Event) override;
    void mouseReleaseEvent(QMouseEvent *Event) override;
    void paintEvent(QPaintEvent *Event) override; // For login render

private:
    bool LoginStatus;
    bool MouseClicked;
    void PaintEventWhenLoggedIn(QPainter &Painter);
    void PaintEventWhenNotLoggedIn(QPainter &Painter);
    void StartLogin();

    QRect AvatarRect;
    QRect InfoRect;
    QRect MailRect;
    QRect NameRect;
    QRect NickRect;
};


#endif