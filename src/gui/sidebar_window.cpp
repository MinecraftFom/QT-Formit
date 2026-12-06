// Code written by zzy89216-gif
// Copyright zzy89216-gif 2026

#include "sidebar_window.h"

#include <QDir>
#include <QEvent>
#include <QFile>
#include <QFileDialog>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMouseEvent>
#include <QPixmap>
#include <QPushButton>
#include <QVBoxLayout>
#include <thread>

namespace Formit::QtUi
{
    static const int SidebarWidth      = 280;
    static const int SidebarHeight     = 560;
    static const int SidebarStripWidth = 44;
    static const int AvatarSize        = 96;

    // Local avatar file chosen by the user on this machine
    static QString AvatarPath()
    {
        return QDir::homePath() + "/.formit/avatar.png";
    }

    SidebarWindow::SidebarWindow(const GitUserAuth &Auth, QWidget *Parent)
        : QWidget(Parent), UserAuth(Auth), Repos(nullptr), Collapsed(false)
    {
        // Queued connections from the network threads stay possible
        qRegisterMetaType<GitRepoProperty>("GitRepoProperty");

        setWindowTitle("FOrMit - Sidebar");
        setWindowFlags(Qt::Tool | Qt::FramelessWindowHint);
        setAttribute(Qt::WA_QuitOnClose, false); // Closing the sidebar must not kill the app
        setFixedSize(SidebarWidth, SidebarHeight);

        auto *RootLayout = new QVBoxLayout(this);
        RootLayout->setContentsMargins(8, 8, 8, 8);
        RootLayout->setSpacing(6);

        // Top row: window controls of the frameless strip
        CollapseButton = new QPushButton("«", this);
        CollapseButton->setFixedSize(28, 28);
        CollapseButton->setToolTip("Hide the sidebar body");
        connect(CollapseButton, &QPushButton::clicked, this, [this]() {
            ApplyCollapsed(!Collapsed);
        });

        CloseButton = new QPushButton("×", this);
        CloseButton->setFixedSize(28, 28);
        CloseButton->setToolTip("Close the sidebar");
        connect(CloseButton, &QPushButton::clicked, this, &QWidget::close);

        auto *TopRow = new QHBoxLayout();
        TopRow->addStretch(1);
        TopRow->addWidget(CollapseButton);
        TopRow->addWidget(CloseButton);
        RootLayout->addLayout(TopRow);

        // Component 1: GitHub user info, same content as the main gui
        UserGroup = new QGroupBox("GitHub user info", this);
        auto *UserLayout = new QVBoxLayout(UserGroup);

        Avatar = new QLabel(UserGroup);
        Avatar->setFixedSize(AvatarSize, AvatarSize);
        Avatar->setAlignment(Qt::AlignCenter);
        Avatar->setWordWrap(true);
        Avatar->setToolTip("Click to choose a local picture as your avatar");
        Avatar->installEventFilter(this);
        UserLayout->addWidget(Avatar);

        UserLabel = new QLabel(UserGroup);
        UserLabel->setWordWrap(true);
        UserLayout->addWidget(UserLabel);

        MailLabel = new QLabel(UserGroup);
        MailLabel->setWordWrap(true);
        MailLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
        UserLayout->addWidget(MailLabel);

        RootLayout->addWidget(UserGroup);

        // Component 2: project list, tapping a row navigates to the main gui
        ProjectGroup = new QGroupBox("Projects", this);
        auto *ProjectLayout = new QVBoxLayout(ProjectGroup);

        ProjectList = new QListWidget(ProjectGroup);
        ProjectLayout->addWidget(ProjectList, 1);

        ReloadButton = new QPushButton("Reload projects", ProjectGroup);
        ProjectLayout->addWidget(ReloadButton);

        StatusLabel = new QLabel(ProjectGroup);
        StatusLabel->setWordWrap(true);
        ProjectLayout->addWidget(StatusLabel);

        RootLayout->addWidget(ProjectGroup, 1);

        connect(ProjectList, &QListWidget::itemClicked, this, &SidebarWindow::ProjectClicked);
        connect(ReloadButton, &QPushButton::clicked, this, &SidebarWindow::LoadRepos);

        UserLabel->setText(QString("@%1").arg(UserAuth.User.UserName? UserAuth.User.UserName: "?"));
        MailLabel->setText(UserAuth.User.UserMail? UserAuth.User.UserMail: "(no email)");

        LoadAvatar();
        LoadRepos();
    }

    bool SidebarWindow::eventFilter(QObject *Watched, QEvent *Event)
    {
        if (Watched == Avatar && Event->type() == QEvent::MouseButtonRelease)
        {
            const QString Chosen = QFileDialog::getOpenFileName(this, "Choose a local avatar", QString(), "Pictures (*.png *.jpg *.jpeg *.bmp *.webp)");
            if (!Chosen.isEmpty())
            {
                QDir::home().mkpath(".formit"); // $HOME/.formit, same directory as the stored session

                const QString Target = AvatarPath();
                if (QFile::exists(Target))
                    QFile::remove(Target);

                if (QFile::copy(Chosen, Target))
                    LoadAvatar();
                else
                    Avatar->setText("Failed to copy\nthe chosen picture");
            }
            return true;
        }

        return QWidget::eventFilter(Watched, Event);
    }

    void SidebarWindow::LoadAvatar()
    {
        const QString Path = AvatarPath();
        if (QFile::exists(Path))
        {
            const QPixmap Picture(Path);
            if (!Picture.isNull())
            {
                Avatar->setPixmap(Picture.scaled(AvatarSize, AvatarSize, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
                return;
            }
        }

        Avatar->setPixmap(QPixmap());
        Avatar->setText("No avatar\n(click to choose\na local picture)");
    }

    void SidebarWindow::ProjectClicked(QListWidgetItem *Item)
    {
        if (!Item || !Repos || Item->data(Qt::UserRole).toInt() < 0)
            return;

        const int Index = Item->data(Qt::UserRole).toInt();
        if (Index < 0 || (size_t) Index >= Repos->Size)
            return;

        const GitRepoProperty &Property = Repos->RepoProperties[Index];
        StatusLabel->setText(QString("Opening %1 in the main gui...")
            .arg(Property.RepoName? Property.RepoName: "?"));

        // The main gui connects here and shows the project settings
        emit ProjectActivated(Property);
    }

    void SidebarWindow::LoadRepos()
    {
        ReloadButton->setEnabled(false);
        ProjectList->clear();
        StatusLabel->setText("Loading projects...");

        const GitUserAuth AuthCopy = UserAuth;
        auto *Ctx = this;

        std::thread([Ctx, AuthCopy]() {
            GitRepoPropertyList *Result = GetAccessibleRepos(AuthCopy);

            QMetaObject::invokeMethod(Ctx, [Ctx, Result]() {
                Ctx->ReloadButton->setEnabled(true);

                if (!Result)
                {
                    Ctx->StatusLabel->setText("Failed to load projects (bad token or no network?).");
                    return;
                }

                // Same policy as the main window: no free function for the
                // list exists yet, reloading replaces the pointer
                Ctx->Repos = Result;
                Ctx->ProjectList->clear();

                for (size_t i = 0; i < Result->Size; i++)
                {
                    const GitRepoProperty &Property = Result->RepoProperties[i];

                    QString Row = QString("%1  -  @%2%3")
                        .arg(Property.RepoName? Property.RepoName: "?",
                             Property.OwnerName? Property.OwnerName: "?",
                             Property.IsPublic? "": "  [private]");

                    QListWidgetItem *Item = new QListWidgetItem(Row, Ctx->ProjectList);
                    Item->setData(Qt::UserRole, (int) i);
                }

                Ctx->StatusLabel->setText(QString("Loaded %1 projects. Tap one to open it in the main gui.").arg(QString::number((qlonglong) Result->Size)));
            }, Qt::QueuedConnection);
        }).detach();
    }

    void SidebarWindow::ApplyCollapsed(bool CollapsedState)
    {
        Collapsed = CollapsedState;

        UserGroup->setVisible(!Collapsed);
        ProjectGroup->setVisible(!Collapsed);

        if (Collapsed)
        {
            setFixedSize(SidebarStripWidth, SidebarHeight);
            CollapseButton->setText("»");
            CollapseButton->setToolTip("Expand the sidebar");
        }
        else
        {
            setFixedSize(SidebarWidth, SidebarHeight);
            CollapseButton->setText("«");
            CollapseButton->setToolTip("Hide the sidebar body");
        }
    }
}
