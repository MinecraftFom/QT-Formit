// Code written by zzy89216-gif
// Copyright zzy89216-gif 2026

#ifndef FORMIT_QTUI_SIDEBAR_WINDOW_H
#define FORMIT_QTUI_SIDEBAR_WINDOW_H

#ifndef __cplusplus
#error This file is a cplusplus header
#endif

#include <QMetaType>
#include <QWidget>

#include <git.h>
#include <git/repo.h>

class QEvent;
class QGroupBox;
class QLabel;
class QListWidget;
class QListWidgetItem;
class QPushButton;

namespace Formit::QtUi
{
    // Sidebar screen: a slim launcher hiding on the screen edge, next to the
    // main gui. Per docs/dev/GUI.md it holds 2 essential components:
    // - GitHub user info (local avatar chosen by the user, username, email)
    // - Project list (tapping a project asks the main gui, through the
    //   ProjectActivated signal, to open that project's settings)
    // The main gui owns this window later on; for now it can run standalone.
    class SidebarWindow : public QWidget
    {
        Q_OBJECT

    public:
        explicit SidebarWindow(const GitUserAuth &Auth, QWidget *Parent = nullptr);

    signals:
        // Emitted when the user picks a project; the main gui should open it
        void ProjectActivated(const GitRepoProperty &Repo);

    protected:
        bool eventFilter(QObject *Watched, QEvent *Event) override; // Avatar click

    private:
        void LoadAvatar();          // Reads the local avatar file, if any
        void LoadRepos();           // Background load of the accessible repos
        void ProjectClicked(QListWidgetItem *Item);
        void ApplyCollapsed(bool CollapsedState);

        GitUserAuth         UserAuth;
        GitRepoPropertyList *Repos;

        QGroupBox   *UserGroup;
        QGroupBox   *ProjectGroup;
        QLabel      *Avatar;
        QLabel      *UserLabel;
        QLabel      *MailLabel;
        QLabel      *StatusLabel;
        QListWidget *ProjectList;
        QPushButton *CollapseButton;
        QPushButton *CloseButton;
        QPushButton *ReloadButton;

        bool Collapsed;
    };
}

Q_DECLARE_METATYPE(GitRepoProperty)

#endif
