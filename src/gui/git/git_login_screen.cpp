// Code written by Fom477
// Copyright Fom477 2026

#define WIDTH 400
#define HEIGHT (WIDTH * 2)

#include <qevent.h>
#include <QPainter>

#include <gui/git/login_screen.h>

Formit::Gui::Git::LoginScreen::FormitLoginScreen::FormitLoginScreen(FormitInstance *Instance, QWidget *Parent) : QWidget(Parent, Qt::FramelessWindowHint), FormitGuiComponent(Instance)
{
    this->AvatarRect = QRect(0, 0, WIDTH, WIDTH);
    this->InfoRect   = QRect(0, WIDTH, WIDTH, WIDTH * 3 / 4);
    this->MailRect   = QRect(0, WIDTH * 7 / 4, WIDTH, WIDTH / 4);
    this->NameRect   = QRect(0, WIDTH * 3 / 2, WIDTH, WIDTH / 4);
    this->NickRect   = QRect(0, WIDTH, WIDTH, WIDTH / 4);

    this->LoginStatus = !(!Instance->GitUser || this->ApplicationInstance->GitUser->User.UserDisplayName == NULL || this->ApplicationInstance->GitUser->User.UserMail == NULL || this->ApplicationInstance->GitUser->User.UserName == NULL || this->ApplicationInstance->GitUser->UserToken == NULL);
    this->MouseClicked = false;
    this->setFixedSize(WIDTH, HEIGHT);
}

void Formit::Gui::Git::LoginScreen::FormitLoginScreen::mousePressEvent(QMouseEvent *Event)
{
    if (Event->button() != Qt::LeftButton || this->MouseClicked)
        return;

    if (!this->AvatarRect.contains(Event->pos()))
        return;

    this->MouseClicked = true;
}

void Formit::Gui::Git::LoginScreen::FormitLoginScreen::mouseReleaseEvent(QMouseEvent *Event)
{
    if (!this->MouseClicked || Event->button() != Qt::LeftButton)
        return;

    this->MouseClicked = false;

    this->StartLogin();
}

void Formit::Gui::Git::LoginScreen::FormitLoginScreen::paintEvent(QPaintEvent *Event)
{
    Q_UNUSED(Event);
    QPainter Painter(this);
    QFont Font = Painter.font();
    Font.setPointSize(this->ApplicationInstance->AppearanceSettings->FontSize);

    if (this->LoginStatus)
        this->PaintEventWhenLoggedIn(Painter);
    else
        this->PaintEventWhenNotLoggedIn(Painter);
}

void Formit::Gui::Git::LoginScreen::FormitLoginScreen::PaintEventWhenLoggedIn(QPainter &Painter)
{
    const char *UserMail = this->ApplicationInstance->GitUser->User.UserMail;
    const char *UserName = this->ApplicationInstance->GitUser->User.UserName;
    const char *UserNick = this->ApplicationInstance->GitUser->User.UserDisplayName;

    // ----- Profile -----

    Painter.drawRect(this->AvatarRect);
    Painter.drawRect(this->InfoRect);
    Painter.drawRect(this->MailRect);
    Painter.drawRect(this->NameRect);
    Painter.drawRect(this->NickRect);
    Painter.setPen(QColor(0xFF, 0xFF, 0xFF));
    if (UserMail)
        Painter.drawText(this->MailRect, Qt::AlignCenter, QString("Mail / %1").arg(UserMail));
    if (UserName)
        Painter.drawText(this->NameRect, Qt::AlignCenter, QString("Name / %1").arg(UserName));
    if (UserNick)
        Painter.drawText(this->NickRect, Qt::AlignCenter, UserNick);
    Painter.setPen(QColor(0, 0, 0));
}

void Formit::Gui::Git::LoginScreen::FormitLoginScreen::PaintEventWhenNotLoggedIn(QPainter &Painter)
{
    // ----- Profile -----

    Painter.drawRect(this->AvatarRect);
    Painter.drawRect(this->InfoRect);
    Painter.drawRect(this->MailRect);
    Painter.drawRect(this->NameRect);
    Painter.drawRect(this->NickRect);
}

void Formit::Gui::Git::LoginScreen::FormitLoginScreen::StartLogin()
{
    this->LoginStatus = true;
    const auto [User, UserToken]      = ::Auth(this->ApplicationInstance->ClientInfo);
    this->ApplicationInstance->GitUser->UserToken = UserToken;
    this->ApplicationInstance->GitUser->User      = User;

    this->update();
}