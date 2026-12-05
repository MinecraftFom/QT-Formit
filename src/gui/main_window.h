// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_QTUI_MAIN_WINDOW_H
#define FORMIT_QTUI_MAIN_WINDOW_H

#include <QMainWindow>

#include <git.h>
#include <git/repo.h>

class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPlainTextEdit;
class QPushButton;

namespace Formit::QtUi
{
    // Main screen: lists every repository the logged-in account owns or can
    // access, then operates on the selected one (invite / list collaborators).
    class MainWindow : public QMainWindow
    {
        Q_OBJECT

    public:
        explicit MainWindow(const GitUserAuth &Auth, QWidget *Parent = nullptr);

    private:
        void LoadRepos();
        void DescribeSelection();
        void InviteCollaborator();
        void ListCollaborators();

        bool SelectedRepo(GitRepoProperty *Out) const;

        GitUserAuth         UserAuth;
        GitRepoPropertyList *Repos;

        QListWidget    *RepoList;
        QLabel         *UserLabel;
        QLabel         *RepoInfoLabel;
        QLineEdit      *CollabNameEdit;
        QComboBox      *PermissionCombo;
        QPlainTextEdit *OutputBox;
        QPushButton    *ReloadButton;
        QPushButton    *LogoutButton;
        QPushButton    *InviteButton;
        QPushButton    *ListButton;
    };
}

#endif
