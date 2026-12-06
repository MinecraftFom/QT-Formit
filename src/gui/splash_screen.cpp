// Code written by Fom477
// Copyright Fom477 2026

#include <QFont>
#include <QPainter>
#include <QPaintEvent>
#include <QThread>

#include <gui/load.h>

Formit::Gui::Load::FormitSplashScreen::FormitSplashScreen(FormitInstance *Application) : ApplicationInstance(Application)
{
    setWindowTitle(static_cast<QString>(Application->InstanceName) + " (v" + Application->Version + ") Splash");
    setMinimumSize(420, 260); // Min 420 * 260
}

void Formit::Gui::Load::FormitSplashScreen::paintEvent(QPaintEvent *Event)
{
    Q_UNUSED(Event);

    auto Painter = QPainter(this);
    if (this->ApplicationInstance->Stager->StageCount <= 0)
    {
        this->UpdateStageStatus(Painter, 0, 10, "Error");
        this->UpdateStepStatus(Painter, 0, 0, 10, "None");
        return;
    }

    const int StageIndex = this->ApplicationInstance->Stager->CurrentStageIndex, StepIndex = this->ApplicationInstance->Stager->CurrentStepIndex;
    if (this->ApplicationInstance->Stager->Stages[StageIndex]->StepCount <= 0)
    {
        this->UpdateStageStatus(Painter, 0, 10, "Idle");
        this->UpdateStepStatus(Painter, 0, 0, 10, "Error");
        return;
    }

    const int StageCount = this->ApplicationInstance->Stager->StageCount, StepCount = this->ApplicationInstance->Stager->Stages[StageIndex]->StepCount;
    const char *StageName = this->ApplicationInstance->Stager->Stages[StageIndex]->DisplayName, *StepName = this->ApplicationInstance->Stager->Stages[StageIndex]->Steps[StepIndex]->DisplayName;
    const char *VStageName = !StageName? "Idle": StageName, *VStepName = !StepName? "Idle": StepName;

    QFont Font = Painter.font();
    Font.setPointSize(this->ApplicationInstance->AppearanceSettings->FontSize);
    Painter.setFont(Font);

    this->UpdateStageStatus(Painter, StageIndex, StageCount, VStageName);
    this->UpdateStepStatus(Painter, StageIndex, StepIndex, StepCount, VStepName);
    this->setWindowTitle(static_cast<QString>(this->ApplicationInstance->InstanceName) + " (v" + this->ApplicationInstance->Version + ") [" + VStageName + " / " + VStepName+ "]");
}

void Formit::Gui::Load::FormitSplashScreen::Load()
{
    StagerInstance *Stager = this->ApplicationInstance->Stager;
    const int StageCount = Stager->StageCount;

    for (int StageIndex = 0; StageIndex < StageCount; StageIndex++) // Stage Index
    {
        Stager->CurrentStepIndex = 0;
        const int StepCount = Stager->Stages[StageIndex]->StepCount;

        for (int StepIndex = 0; StepIndex < StepCount; StepIndex++)
        {
            Stager->Stages[StageIndex]->Steps[StepIndex]->DoStep(Stager, Stager->Stages[StageIndex], Stager->Stages[StageIndex]->Steps[StepIndex]);
            Stager->CurrentStepIndex = StepIndex;

            QMetaObject::invokeMethod(this, [this]() { this->update(); }, Qt::QueuedConnection);
            // sleep(1); // Delay between each step
        }

        Stager->CurrentStageIndex = StageIndex;
        // sleep(5); // Delay between each stage
    }
}

// Located at x 1/2, y 3/4
void Formit::Gui::Load::FormitSplashScreen::UpdateStageStatus(QPainter &Painter, const int StageIndex, const int StageCount, const char *StageName) const
{
    const int Width = this->width(), Height = this->height(), FontSize = Painter.font().pointSize();

    if (StageCount <= 0)
        return;

    QString ProgressionBarText = StageName;
    ProgressionBarText = ProgressionBarText.append(" (").append(QString::number(StageIndex + 1)).append(" / ").append(QString::number(StageCount)).append(")");

    const int TextLength = static_cast<int>(ProgressionBarText.length()), TextDisplayLength = TextLength * FontSize;
    // const int CentralX = Width / 2 - TextDisplayLength / 2, CentralY = Height * 13 / 16; // First comes the multiplication in prevention of the accuracy loss
    const int SizeWidth = Width * 4 / 5, SizeHeight = Height * 3 / 40, StageSizeWidth = SizeWidth * (StageIndex + 1) / StageCount, LeftX = Width / 10, TopY = Height * 31 / 40; // Some calculations

    // Update stage bar background
    Painter.fillRect(LeftX, TopY, SizeWidth, SizeHeight, QColor(this->ApplicationInstance->AppearanceSettings->LoadingScreen->StageBarBgColorHex));

    // Update stage bar
    Painter.fillRect(LeftX, TopY, StageSizeWidth, SizeHeight, QColor(this->ApplicationInstance->AppearanceSettings->LoadingScreen->StageBarColorHex));

    // Update stage description text
    Painter.setPen(QColor(this->ApplicationInstance->AppearanceSettings->LoadingScreen->StageFontColorHex));
    Painter.drawText(LeftX, TopY, SizeWidth, SizeHeight, Qt::AlignCenter, ProgressionBarText);

    // Back to the beginning -- r906
    Painter.setPen(QColor(255, 255, 255));
}

void Formit::Gui::Load::FormitSplashScreen::UpdateStepStatus(QPainter &Painter, const int StageIndex, const int StepIndex, const int StepCount, const char *StepName) const
{
    const int Width = this->width(), Height = this->height(), FontSize = Painter.font().pointSize();
    if (StepCount <= 0)
        return;

    QString ProgressionBarText = StepName;
    ProgressionBarText = ProgressionBarText.append(" (").append(QString::number(StepIndex + 1)).append(" / ").append(QString::number(StepCount)).append(")");

    const int TextLength = static_cast<int>(ProgressionBarText.length()), TextDisplayLength = TextLength * FontSize;
    // const int CentralX = Width / 2 - TextDisplayLength / 2, CentralY = Height * 15 / 16; // First comes the multiplication in prevention of the accuracy loss
    const int SizeWidth = Width * 4 / 5, SizeHeight = Height * 3 / 40, StepSizeWidth = SizeWidth * (StepIndex + 1) / StepCount, LeftX = Width / 10, TopY = Height * 9 / 10; // Some calculations

    // Update stage bar background
    Painter.fillRect(LeftX, TopY, SizeWidth, SizeHeight, QColor(this->ApplicationInstance->AppearanceSettings->LoadingScreen->StepBarBgColorHex));

    // Update stage bar
    Painter.fillRect(LeftX, TopY, StepSizeWidth, SizeHeight, QColor(this->ApplicationInstance->AppearanceSettings->LoadingScreen->StepBarColorHex));

    // Update stage description text
    Painter.setPen(QColor(this->ApplicationInstance->AppearanceSettings->LoadingScreen->StepFontColorHex));
    Painter.drawText(LeftX, TopY, SizeWidth, SizeHeight, Qt::AlignCenter, ProgressionBarText);

    // Back to the beginning -- r906
    Painter.setPen(QColor(255, 255, 255));
}

void Formit::Gui::Load::FormitSplashScreen::StartLoadInBackground()
{
    QThread *WorkerThread = QThread::create([this]() {
        this->Load();
    });

    connect(WorkerThread, &QThread::finished, WorkerThread, &QObject::deleteLater);
    WorkerThread->start();
}