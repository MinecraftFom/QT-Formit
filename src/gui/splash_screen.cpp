// Code written by Fom477
// Copyright Fom477 2026

#include <QPainter>
#include <QPaintEvent>
#include <QThread>

#include <gui/load.h>

Formit::Gui::Load::FormitSplashScreen::FormitSplashScreen(FormitInstance *Application) : ApplicationInstance(Application)
{
    this->Context = new LoadingBarContext(static_cast<QString>(Application->InstanceName) + " (v" + Application->Version + ") Splash", QList<LoadingBarObject *>());
    this->Context->Bar.append(new LoadingBarObject(
        "",
        0,
        0,
        0,
        this->ApplicationInstance->AppearanceSettings->LoadingScreen->StageFontColorHex,
        this->ApplicationInstance->AppearanceSettings->LoadingScreen->StageBarColorHex,
        this->ApplicationInstance->AppearanceSettings->LoadingScreen->StageBarBgColorHex
        ));

    this->Context->Bar.append(new LoadingBarObject(
        "",
        0,
        0,
        1,
        this->ApplicationInstance->AppearanceSettings->LoadingScreen->StepFontColorHex,
        this->ApplicationInstance->AppearanceSettings->LoadingScreen->StepBarColorHex,
        this->ApplicationInstance->AppearanceSettings->LoadingScreen->StepBarBgColorHex
        ));

    setWindowTitle(this->Context->WinTitle);
    setMinimumSize(420, 260); // Min 420 * 260
}

void Formit::Gui::Load::FormitSplashScreen::paintEvent(QPaintEvent *Event)
{
    Q_UNUSED(Event);

    auto Painter = QPainter(this);
    if (this->ApplicationInstance->Stager->StageCount <= 0)
    {
        this->UpdateStatusBar(0, 0, 10, "Error");
        this->UpdateStatusBar(1, 0, 10, "Idle");
        this->RenderStatusBar(0, Painter);
        this->RenderStatusBar(1, Painter);
        Log(this->ApplicationInstance->Logger, ERROR, "Invalid stage count");
        return;
    }

    const int StageIndex = this->ApplicationInstance->Stager->CurrentStageIndex, StepIndex = this->ApplicationInstance->Stager->CurrentStepIndex;
    if (this->ApplicationInstance->Stager->Stages[StageIndex]->StepCount <= 0)
    {
        this->UpdateStatusBar(1, 0, 10, "Error");
        this->RenderStatusBar(1, Painter);
        Log(this->ApplicationInstance->Logger, ERROR, "Invalid step count");
        return;
    }

    const int StageCount = this->ApplicationInstance->Stager->StageCount, StepCount = this->ApplicationInstance->Stager->Stages[StageIndex]->StepCount;
    const char *StageName = this->ApplicationInstance->Stager->Stages[StageIndex]->DisplayName, *StepName = this->ApplicationInstance->Stager->Stages[StageIndex]->Steps[StepIndex]->DisplayName;
    const char *VStageName = !StageName? "Idle": StageName, *VStepName = !StepName? "Idle": StepName;

    QFont Font = Painter.font();
    Font.setPointSize(this->ApplicationInstance->AppearanceSettings->FontSize);
    Painter.setFont(Font);

    this->UpdateStatusBar(0, StageIndex, StageCount, VStageName);
    this->UpdateStatusBar(1, StepIndex, StepCount, VStepName);
    this->RenderStatusBar(0, Painter);
    this->RenderStatusBar(1, Painter);
    this->Context->WinTitle = QString("%1 (v%2) + [%3 / %4]").arg(this->ApplicationInstance->InstanceName, this->ApplicationInstance->Version, VStageName, VStepName);
    this->setWindowTitle(this->Context->WinTitle);
}

void Formit::Gui::Load::FormitSplashScreen::Load()
{
    StagerInstance *Stager = this->ApplicationInstance->Stager;
    const int StageCount = Stager->StageCount;

    Log(this->ApplicationInstance->Logger, INFO, QString("Running bootstrap, total %1 stage(s).").arg(StageCount).toUtf8());
    for (int StageIndex = 0; StageIndex < StageCount; StageIndex++) // Stage Index
    {
        Stager->CurrentStepIndex = 0;
        Stager->CurrentStageIndex = StageIndex;
        Log(this->ApplicationInstance->Logger, INFO, QString("Running stage '%1'[%2], total %3 step(s).").arg(Stager->Stages[StageIndex]->DisplayName).arg(StageIndex + 1).arg(Stager->Stages[StageIndex]->StepCount).toUtf8());
        const int StepCount = Stager->Stages[StageIndex]->StepCount;

        SwitchPrefix(this->ApplicationInstance->Logger, Stager->Stages[StageIndex]->DisplayName);
        for (int StepIndex = 0; StepIndex < StepCount; StepIndex++)
        {
            Log(this->ApplicationInstance->Logger, INFO, QString("Running step '%1'[%2] (%3 / %4).").arg(Stager->Stages[StageIndex]->Steps[StepIndex]->DisplayName).arg(StageIndex + 1).arg(StepIndex + 1).arg(StepCount).toUtf8());
            Stager->CurrentStepIndex = StepIndex;
            Stager->Stages[StageIndex]->Steps[StepIndex]->DoStep(this->ApplicationInstance, Stager, Stager->Stages[StageIndex], Stager->Stages[StageIndex]->Steps[StepIndex]);

            QMetaObject::invokeMethod(this, [this]() { this->update(); }, Qt::QueuedConnection);
            Log(this->ApplicationInstance->Logger, INFO, QString("Finished step '%1'[%2] (%3 / %4).").arg(Stager->Stages[StageIndex]->Steps[StepIndex]->DisplayName).arg(StageIndex + 1).arg(StepIndex + 1).arg(StepCount).toUtf8());
        }

        Log(this->ApplicationInstance->Logger, INFO, QString("Finished stage '%1'[%2].").arg(Stager->Stages[StageIndex]->DisplayName).arg(StageIndex + 1).toUtf8());
    }

    RemovePrefix(this->ApplicationInstance->Logger);
    Log(this->ApplicationInstance->Logger, INFO, "Finished bootstrap.");
    sleep(1);
    this->close();
}

void Formit::Gui::Load::FormitSplashScreen::RenderStatusBar(const int BarId, QPainter &Painter) const
{
    Log(this->ApplicationInstance->Logger, INFO, QString("Rendering bar %1.").arg(BarId).toUtf8());

    const LoadingBarObject *Bar = this->Context->Bar[BarId];

    const int Width = this->width(), Height = this->height();
    const int CurrentIndex = Bar->CurrentIndex, MaxIndex = Bar->MaxIndex;

    const int X = (Width - GET_COORDS(Width, LOADING_BAR_WIDTH)) / 2, Y = GET_COORDS(Height, LOADING_BAR_GRID_Y) + GET_COORDS(Height, (LOADING_BAR_HEIGHT + LOADING_BAR_SPACE) * Bar->Sequence);

    const QString ProgressText= Bar->CurrentText;
    const QString ProgressionText = QString::number(Bar->CurrentIndex + 1) + " / " + QString::number(Bar->MaxIndex);

    const QString Text = ProgressText + "(" + ProgressionText + ")";
    const int SizeWidth = GET_COORDS(Width, LOADING_BAR_WIDTH), SizeHeight = GET_COORDS(Height, LOADING_BAR_HEIGHT);
    const int XSilhouette = GET_COORDS(Width, LOADING_BAR_SILHOUETTE), YSilhouette = GET_COORDS(Height, LOADING_BAR_SILHOUETTE);

    Painter.fillRect(X, Y, SizeWidth, SizeHeight, Bar->FrontColor); // Added a silhouette
    Painter.fillRect(X + XSilhouette, Y + YSilhouette, SizeWidth - XSilhouette * 2, SizeHeight - YSilhouette * 2, Bar->BackColor);
    Painter.fillRect(X + XSilhouette, Y + YSilhouette, SizeWidth * (CurrentIndex + 1) / MaxIndex - XSilhouette * 2, SizeHeight - YSilhouette * 2, Bar->FrontColor); // I know the arithmetic operations here are useless, but why not?
    Painter.setPen(Bar->FontColor);
    Painter.drawText(X, Y, SizeWidth, SizeHeight, Qt::AlignmentFlag::AlignCenter, Text);
    // Painter.drawText(X, Y, SizeWidth * (CurrentIndex + 1) / MaxIndex, SizeHeight, Qt::AlignmentFlag::AlignCenter, Text); // Deprecated
    Painter.setPen(QColor(255, 255, 255));
}

void Formit::Gui::Load::FormitSplashScreen::UpdateStatusBar(const int BarId, const int CurrentIndex, const int MaxIndex, const QString &Text) const
{
    LoadingBarObject *Bar = this->Context->Bar[BarId];
    Bar->CurrentIndex = CurrentIndex;
    Bar->MaxIndex     = MaxIndex;
    Bar->CurrentText  = Text;
}

void Formit::Gui::Load::FormitSplashScreen::StartLoadInBackground()
{
    QThread *WorkerThread = QThread::create([this]() {
        this->Load();
    });

    connect(WorkerThread, &QThread::finished, WorkerThread, &QObject::deleteLater);
    WorkerThread->start();
}