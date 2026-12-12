// Code written by Fom477
// Copyright Fom477 2026

#include <stdlib.h>

#include <stage.h>

void FreeStager(StagerInstance *Instance)
{
    for (size_t StageIndex = 0; StageIndex < Instance->StageCount; StageIndex++)
    {
        Stage *Stage = Instance->Stages[StageIndex];
        for (size_t StepIndex = 0; StepIndex < Stage->StepCount; StepIndex++)
            free(Stage->Steps[StepIndex]);

        free(Stage);
    }

    free(Instance);
}

StagerInstance *InitStager()
{
    StagerInstance *Instance = malloc(sizeof(StagerInstance));
    Instance->StageCount = 0;

    Instance->CurrentStageIndex = 0;
    Instance->CurrentStepIndex  = 0;
    return Instance;
}

StagerInstance *RegisterStage(StagerInstance *Instance, const int Index, const char *DisplayName)
{
    const int Size = Instance->StageCount <= Index? Index + 1: Instance->StageCount;

    Stage *NewStage     = malloc(sizeof(Stage));
    StagerInstance *New = realloc(Instance, sizeof(StagerInstance) + sizeof(Stage) * Size);

    NewStage->DisplayName   = DisplayName;
    NewStage->StageSequence = Index;
    NewStage->StepCount     = 0;

    New->StageCount    = Size;
    New->Stages[Index] = NewStage;

    return New;
}

void RegisterStep(StagerInstance *Instance, const int StageIndex, const int Index, const char *DisplayName, int (*SteppingFunction)(FormitInstance *Application, StagerInstance *Instance, Stage *Stage, Step *Step))
{
    const Stage *Original = Instance->Stages[StageIndex];
    const int Size        = Original->StepCount <= Index? Index + 1: Original->StepCount;

    Step *NewStep = malloc(sizeof(Step));
    Stage *New    = realloc(Instance->Stages[StageIndex], sizeof(Stage) + sizeof(Step) * Size);

    NewStep->DisplayName  = DisplayName;
    NewStep->StepSequence = Index;
    NewStep->DoStep       = SteppingFunction;

    New->StepCount    = Size;
    New->Steps[Index] = NewStep;

    Instance->Stages[StageIndex] = New;
}