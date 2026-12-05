// Code written by Fom477
// Copyright Fom477 2026

#include "main_window.h"

#include <QApplication>
#include <QComboBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <thread>

#include <api/appdata.h>
#include <git/co.h>

namespace Formit::QtUi
{
    MainWindow::MainWindow(const GitUserAuth &Auth, QWidget *Parent)
        : QMainWindow(Parent), UserAuth(Auth), Repos(nullptr)
    {
        setWindowTitle("FOrMit");
        resize(880, 560);

        auto *Central = new QWidget(this);
        setCentralWidget(Central);

        auto *Root   = new QHBoxLayout(Central);
        auto *Left   = new QVBoxLayout();
        auto *Right  = new QVBoxLayout();

        UserLabel = new QLabel(this);
        RepoList  = new QListWidget(this);
        ReloadButton = new QPushButton("Reload repositories", this);
        LogoutButton = new QPushButton("Logout (clears the stored session)", this);

        Left->addWidget(UserLabel);
        Left->addWidget(RepoList, 1);
        Left->addWidget(ReloadButton);
        Left->addWidget(LogoutButton);

        Root->addLayout(Left, 1);

        RepoInfoLabel = new QLabel("Select a repository.", this);
        RepoInfoLabel->setWordWrap(true);
        Right->addWidget(RepoInfoLabel);

        auto *CollabGroup = new QGroupBox("Collaborators of the selected repository", this);
        auto *CollabLayout = new QVBoxLayout(CollabGroup);

        CollabNameEdit = new QLineEdit(CollabGroup);
        CollabNameEdit->setPlaceholderText("GitHub username to invite");

        PermissionCombo = new QComboBox(CollabGroup);
        PermissionCombo->addItems({"pull", "triage", "push", "maintain", "admin"});
        PermissionCombo->setCurrentText("push");

        InviteButton = new QPushButton("Invite collaborator", CollabGroup);
        ListButton   = new QPushButton("List collaborators", CollabGroup);

        OutputBox = new QPlainTextEdit(CollabGroup);
        OutputBox->setReadOnly(true);

        CollabLayout->addWidget(CollabNameEdit);
        CollabLayout->addWidget(PermissionCombo);
        CollabLayout->addWidget(InviteButton);
        CollabLayout->addWidget(ListButton);
        CollabLayout->addWidget(OutputBox, 1);

        Right->addWidget(CollabGroup, 1);
        Root->addLayout(Right, 2);

        connect(RepoList, &QListWidget::itemSelectionChanged, this, &MainWindow::DescribeSelection);
        connect(ReloadButton, &QPushButton::clicked, this, &MainWindow::LoadRepos);
        connect(InviteButton, &QPushButton::clicked, this, &MainWindow::InviteCollaborator);
        connect(ListButton,   &QPushButton::clicked, this, &MainWindow::ListCollaborators);
        connect(LogoutButton, &QPushButton::clicked, this, []() {
            // Clear the stored session, then leave. In-flight network threads
            // may still post back - exiting via quit() keeps it simple.
            RemoveStoredAuth();
            qApp->quit();
        });

        UserLabel->setText(QString("Logged in as @%1").arg(UserAuth.User.UserName? UserAuth.User.UserName: "?"));
        LoadRepos();
    }

    bool MainWindow::SelectedRepo(GitRepoProperty *Out) const
    {
        const QListWidgetItem *Item = RepoList->currentItem();
        if (!Item || !Repos || Item->data(Qt::UserRole).toInt() < 0)
            return false;

        const int Index = Item->data(Qt::UserRole).toInt();
        if (Index < 0 || (size_t) Index >= Repos->Size)
            return false;

        *Out = Repos->RepoProperties[Index];
        return true;
    }

    void MainWindow::LoadRepos()
    {
        ReloadButton->setEnabled(false);
        InviteButton->setEnabled(false);
        ListButton->setEnabled(false);
        RepoInfoLabel->setText("Loading repositories...");

        const GitUserAuth AuthCopy = UserAuth;
        auto *Ctx = this;

        std::thread([Ctx, AuthCopy]() {
            GitRepoPropertyList *Result = GetAccessibleRepos(AuthCopy);

            QMetaObject::invokeMethod(Ctx, [Ctx, Result]() {
                Ctx->ReloadButton->setEnabled(true);
                Ctx->InviteButton->setEnabled(true);
                Ctx->ListButton->setEnabled(true);

                if (!Result)
                {
                    Ctx->RepoInfoLabel->setText("Failed to load repositories (bad token or no network?).");
                    return;
                }

                Ctx->Repos = Result;
                Ctx->RepoList->clear();

                for (size_t i = 0; i < Result->Size; i++)
                {
                    const GitRepoProperty &Property = Result->RepoProperties[i];

                    QString Row = QString("%1  -  @%2%3")
                        .arg(Property.RepoName? Property.RepoName: "?",
                             Property.OwnerName? Property.OwnerName: "?",
                             Property.IsPublic? "": "  [private]");

                    QListWidgetItem *Item = new QListWidgetItem(Row, Ctx->RepoList);
                    Item->setData(Qt::UserRole, (int) i);
                }

                Ctx->RepoInfoLabel->setText(QString("Loaded %1 repositories. Pick one on the left.").arg(QString::number((qlonglong) Result->Size)));
            }, Qt::QueuedConnection);
        }).detach();
    }

    void MainWindow::DescribeSelection()
    {
        GitRepoProperty Property;
        if (!SelectedRepo(&Property))
        {
            RepoInfoLabel->setText("Select a repository.");
            return;
        }

        RepoInfoLabel->setText(QString("%1 (owner @%2, %3)\n%4")
            .arg(Property.RepoName? Property.RepoName: "?",
                 Property.OwnerName? Property.OwnerName: "?",
                 Property.IsPublic? "public": "private",
                 (Property.RepoDesc && *Property.RepoDesc)? Property.RepoDesc: "(no description)"));
    }

    void MainWindow::InviteCollaborator()
    {
        GitRepoProperty Property;
        if (!SelectedRepo(&Property))
        {
            OutputBox->appendPlainText("Select a repository first.");
            return;
        }

        const QByteArray Target = CollabNameEdit->text().toUtf8();
        if (Target.isEmpty())
        {
            OutputBox->appendPlainText("Type the GitHub username to invite first.");
            return;
        }

        const QByteArray Permission = PermissionCombo->currentText().toUtf8();
        const QByteArray Owner(Property.OwnerName? Property.OwnerName: UserAuth.User.UserName);
        const QByteArray Repo(Property.RepoName? Property.RepoName: "");

        InviteButton->setEnabled(false);
        OutputBox->appendPlainText(QString("Inviting @%1 to %2/%3 as %4 ...")
            .arg(QString::fromUtf8(Target), QString::fromUtf8(Owner), QString::fromUtf8(Repo), QString::fromUtf8(Permission)));

        const GitUserAuth AuthCopy = UserAuth;
        auto *Ctx = this;

        std::thread([Ctx, AuthCopy, Owner, Repo, Target, Permission]() {
            char *Response = AddCollaboratorOn(AuthCopy, Owner.constData(), Repo.constData(), Target.constData(), Permission.constData());

            QMetaObject::invokeMethod(Ctx, [Ctx, Response]() {
                Ctx->InviteButton->setEnabled(true);

                if (!Response)
                    Ctx->OutputBox->appendPlainText("Invite failed (no network?).");
                else
                {
                    // GitHub returns 201 with the invite payload, or 204 when
                    // the user was already a collaborator
                    const bool Ok = strstr(Response, "\"id\"") || strlen(Response) == 0;
                    Ctx->OutputBox->appendPlainText(Ok? "Invite sent (or the user already has access)."
                                                       : QString("Unexpected response: %1").arg(QString::fromUtf8(Response).left(300)));
                    free(Response);
                }
            }, Qt::QueuedConnection);
        }).detach();
    }

    void MainWindow::ListCollaborators()
    {
        GitRepoProperty Property;
        if (!SelectedRepo(&Property))
        {
            OutputBox->appendPlainText("Select a repository first.");
            return;
        }

        const QByteArray Owner(Property.OwnerName? Property.OwnerName: UserAuth.User.UserName);
        const QByteArray Repo(Property.RepoName? Property.RepoName: "");

        ListButton->setEnabled(false);
        OutputBox->appendPlainText(QString("Listing collaborators of %1/%2 ...").arg(QString::fromUtf8(Owner), QString::fromUtf8(Repo)));

        const GitUserAuth AuthCopy = UserAuth;
        auto *Ctx = this;

        std::thread([Ctx, AuthCopy, Owner, Repo]() {
            GitCollaboratorList *List = GetCollaboratorsOn(AuthCopy, Owner.constData(), Repo.constData());

            QString Report;
            if (!List)
                Report = "Failed to list collaborators (bad token or no network?).";
            else if (List->Size == 0)
                Report = "No collaborators found.";
            else
            {
                Report = QString("%1 collaborator(s):").arg(QString::number((qlonglong) List->Size));
                for (size_t i = 0; i < List->Size; i++)
                {
                    const GitCollaborator &User = List->Users[i];

                    QStringList Flags;
                    if (User.PermissionAdmin)    Flags << "admin";
                    if (User.PermissionMaintain) Flags << "maintain";
                    if (User.PermissionPush)     Flags << "push";
                    if (User.PermissionTriage)   Flags << "triage";
                    if (User.PermissionPull)     Flags << "pull";

                    Report += QString("\n  @%1 (%2)").arg(User.Name? User.Name: "?", Flags.join(", "));
                }
            }

            QMetaObject::invokeMethod(Ctx, [Ctx, Report]() {
                Ctx->ListButton->setEnabled(true);
                Ctx->OutputBox->appendPlainText(Report);
            }, Qt::QueuedConnection);
        }).detach();
    }
}
