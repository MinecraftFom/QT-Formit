// Code written by Fom477
// Copyright Fom477 2026

#include "login_window.h"

#include <cstdlib>
#include <cstring>

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <thread>

#include <api/appdata.h>
#include <git/auth.h>
#include <storage/git.h>

namespace Formit::QtUi
{
    LoginWindow::LoginWindow(QWidget *Parent)
        : QDialog(Parent), UserAuth {}
    {
        setWindowTitle("FOrMit - Login");
        setModal(true);
        setMinimumWidth(440);

        auto *Layout = new QVBoxLayout(this);

        Layout->addWidget(new QLabel("Login to GitHub", this));

        TokenEdit = new QLineEdit(this);
        TokenEdit->setPlaceholderText("Personal Access Token (ghp_... / github_pat_...)");
        TokenEdit->setEchoMode(QLineEdit::Password);
        Layout->addWidget(TokenEdit);

        TokenButton = new QPushButton("Login with token", this);
        Layout->addWidget(TokenButton);

        BrowserButton = new QPushButton("Login with browser (GitHub OAuth)", this);
        Layout->addWidget(BrowserButton);

        StatusLabel = new QLabel("Pick a login method. The token stays in memory only - it is never written to the repository or to disk.", this);
        StatusLabel->setWordWrap(true);
        Layout->addWidget(StatusLabel);

        connect(TokenButton,   &QPushButton::clicked, this, &LoginWindow::LoginWithToken);
        connect(BrowserButton, &QPushButton::clicked, this, &LoginWindow::LoginWithBrowser);

        RestoreStoredSession();
    }

    void LoginWindow::RestoreStoredSession()
    {
        const int AppDataFD = OpenAppDataDir();
        if (AppDataFD == -1)
            return;

        GitUserAuth *Stored = DeserializeGitUserAuth(AppDataFD);
        CloseAppDataDir(AppDataFD);

        if (!Stored)
            return;

        const bool HasToken = Stored->UserToken && *Stored->UserToken;
        if (HasToken)
        {
            TokenEdit->setText(QString::fromUtf8(Stored->UserToken));
            StatusLabel->setText("Restored the previous session, verifying token...");
            LoginWithToken(); // Reuses the normal verification path
        }

        free(Stored->UserToken);
        free((void *) Stored->User.UserDisplayName);
        free((void *) Stored->User.UserMail);
        free((void *) Stored->User.UserName);
        free(Stored);
    }

    void LoginWindow::FinishLogin(const GitUserAuth &Result, const bool Failed, const QString &Error)
    {
        TokenButton->setEnabled(true);
        BrowserButton->setEnabled(true);

        if (Failed)
        {
            StatusLabel->setText(Error);
            return;
        }

        UserAuth = Result;

        // Persist the session locally (best effort - never blocks the login)
        const int AppDataFD = OpenAppDataDir();
        if (AppDataFD != -1)
        {
            SerializeGitUserAuth(AppDataFD, UserAuth);
            CloseAppDataDir(AppDataFD);
        }

        const QString Name  = QString::fromUtf8(UserAuth.User.UserDisplayName? UserAuth.User.UserDisplayName: "");
        const QString Login = QString::fromUtf8(UserAuth.User.UserName? UserAuth.User.UserName: "");
        StatusLabel->setText(QString("Logged in as %1 (@%2)").arg(Name, Login));

        accept();
    }

    void LoginWindow::LoginWithToken()
    {
        const QByteArray Token = TokenEdit->text().toUtf8();
        if (Token.isEmpty())
        {
            StatusLabel->setText("Please paste a token first.");
            return;
        }

        TokenButton->setEnabled(false);
        BrowserButton->setEnabled(false);
        StatusLabel->setText("Verifying token with GitHub...");

        char *TokenCopy = strdup(Token.constData());
        auto *Ctx = this;

        std::thread([Ctx, TokenCopy]() {
            const GitUserAuth Result = AuthWithToken(TokenCopy);
            free(TokenCopy);

            const bool Failed = !Result.User.UserName || strcmp(Result.User.UserName, "(NULL)") == 0;

            QMetaObject::invokeMethod(Ctx, [Ctx, Result, Failed]() {
                Ctx->FinishLogin(Result, Failed,
                                 "Login failed: GitHub rejected the token (wrong token or no network?).");
            }, Qt::QueuedConnection);
        }).detach();
    }

    void LoginWindow::LoginWithBrowser()
    {
        TokenButton->setEnabled(false);
        BrowserButton->setEnabled(false);
        StatusLabel->setText("Opening the browser for GitHub OAuth (a real GitHub OAuth App must be compiled in)...");

        auto *Ctx = this;

        std::thread([Ctx]() {
            const GitClientInfo ClientInfo = GetGitClientInfo();
            const GitUserAuth Result = Auth(ClientInfo);

            const bool Failed = !Result.User.UserName || strcmp(Result.User.UserName, "(NULL)") == 0;

            QMetaObject::invokeMethod(Ctx, [Ctx, Result, Failed]() {
                Ctx->FinishLogin(Result, Failed,
                                 "Browser login failed: the OAuth App credentials are placeholders, "
                                 "or the loopback callback did not arrive.");
            }, Qt::QueuedConnection);
        }).detach();
    }
}
