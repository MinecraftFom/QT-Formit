// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_GUI_LOAD
#define FORMIT_GUI_LOAD 1
#include <QWidget>

#include <formit.h>

#ifndef __cplusplus
#error This file is a cplusplus header
#endif

namespace Formit::Gui::Load
{
    class FormitSplashScreen;
}

class Formit::Gui::Load::FormitSplashScreen : public QWidget
{
    Q_OBJECT

public:
    explicit FormitSplashScreen(FormitInstance *Application);
    void     Load();
    void     StartLoadInBackground();

protected:
    void paintEvent(QPaintEvent *Event) override;

private:
    FormitInstance *ApplicationInstance;

    void UpdateStageStatus(QPainter &Painter, int StageIndex, int StageCount, const char *StageName) const;
    void UpdateStepStatus (QPainter &Painter, int StageIndex, int StepIndex, int StepCount, const char *StepName) const;
};

#endif