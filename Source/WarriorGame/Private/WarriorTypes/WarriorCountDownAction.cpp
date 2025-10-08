// LYQ All Rights Reserved


#include "WarriorTypes/WarriorCountDownAction.h"

void FWarriorCountDownAction::UpdateOperation(FLatentResponse& Response)
{
	if (bNeedToCancel)
	{
		CountDownOutput=EWarriorCooldownActionOutput::Canceled;

		Response.FinishAndTriggerIf(true,ExecutionFunction,OutputLink,CallbackTarget);

		return;
	}

	if (ElapsedTimeSinceStart >=TotalCountDownTime)
	{
		CountDownOutput=EWarriorCooldownActionOutput::Completed;
		
		Response.FinishAndTriggerIf(true,ExecutionFunction,OutputLink,CallbackTarget);

		return;
	}

	if (ElapsedInterval<UpdateInterval)
	{
		ElapsedInterval+=Response.ElapsedTime();
	}
	else
	{
		ElapsedTimeSinceStart+= UpdateInterval>0.f?UpdateInterval:Response.ElapsedTime();

		OutRemainingTime = TotalCountDownTime - ElapsedTimeSinceStart;

		CountDownOutput=EWarriorCooldownActionOutput::Updated;

		Response.TriggerLink(ExecutionFunction,OutputLink,CallbackTarget);

		ElapsedInterval = 0.f;
	}
	
}

void FWarriorCountDownAction::CancelAction()
{
	bNeedToCancel = true;
}
