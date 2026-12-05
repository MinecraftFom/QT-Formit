// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_QTUI_LOGIN_WINDOW_H
#define FORMIT_QTUI_LOGIN_WINDOW_H

#include <QDialog>

#include <git.h>

class QLineEdit;
class QPushButton;
class QLabel;

namespace Formit::QtUi
{
    // First screen: log in to GitHub either with an existing Personal Access
    // Token, or through the browser OAuth flow. The token is kept in memory
    // only - it is never written to disk by this window.
    class LoginWindow : public QDialog
    {
        Q_OBJECT

    public:
        explicit LoginWindow(QWidget *Parent = nullptr);

        const GitUserAuth &GetAuth() const { return UserAuth; }

    private:
        void LoginWithToken();
        void LoginWithBrowser();
        void FinishLogin(const GitUserAuth &Result, bool Failed, const QString &Error);
        void RestoreStoredSession(); // Auto-login when a stored session exists

        GitUserAuth  UserAuth;
        QLineEdit   *TokenEdit;
        QPushButton *TokenButton;
        QPushButton *BrowserButton;
        QLabel      *StatusLabel;
    };
}

#endif
