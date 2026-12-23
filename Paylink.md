Design pattern (Q1)

Pick the pattern you can show best. I suggest Adapter.

"I'll talk about the Adapter pattern. It is in src/PayLink.Api/Integrations: the interface is IBillerAdapter, and there is one adapter per biller, ElectroCoAdapter, AquaCoAdapter and TopUpNetAdapter, each using its own client. The problem it solves is that the three billers speak different protocols: ElectroCo is REST and JSON, AquaCo is SOAP-style XML with its own error codes, and TopUpNet answers 'accepted' and calls back later. The payment code only knows IBillerAdapter and asks for InquireAsync, PayAsync and RequeryAsync. Without it, the payment flow would be full of if biller == ... and XML or JSON details, and adding a new biller would change existing modules. With it, a new biller needs only a new adapter and configuration, which is hard case 8."

If you are asked about fees, fraud or payment states, use State: src/PayLink.Api/Payments/PaymentStateMachine.cs holds the nine allowed moves from section 2.5, and CanMoveTo refuses everything else. Without it, any code could move a payment from Completed to Failed. Open docs/patterns/State.md to see how your team describes it, and say it the same way.

Biller timeout (Q2, ElectroCo 10 seconds)

"ElectroCo does not answer within 10 seconds. ElectroCoClient catches the cancellation and returns BillerOutcome.Timeout. The payment goes Initiated, then FundsHeld, then SentToBiller, and the orchestrator moves it to Unknown with the event BILLER_TIMEOUT. The customer's money stays held, the held balance stays 352.50, and no refund is made, because the brief says an Unknown payment is never refunded automatically. The customer gets a 202 and a 'being processed' message. Later a re-query job asks the biller again. If the biller confirms, the payment becomes Completed and the hold becomes a charge. If it refuses, the payment becomes Failed, the hold is released and it becomes Refunded."

[check] the 10 seconds: the first grep shows where it is applied. Also check NextRequeryAt: in our earlier test it stayed empty, so the 1, 5 and 15 minute schedule may still not be applied. Tell the truth if so.

Biller refuses (Q2, AquaCo error code)

This is the one we ran, so you can answer from real output.

"AquaCo answers with the code AQ-201, payment exceeds the bill amount. AquaCoClient maps it to a refusal with the reason 'Amount is above the bill amount'. The payment goes FundsHeld, SentToBiller, Failed, then Refunded. The orchestrator calls my wallet service's ReleaseAsync, which writes two ledger entries, minus 102.50 from Held and plus 102.50 into Available, so the wallet returns to its previous balance. The customer sees a 422 with the reason, and receives an SMS and a push message that the payment failed."

[check] The history should have no Unknown step after C's fix. If it does, say so.

Message broker (Q3)

"We use RabbitMQ, in docker-compose.yml, with the code in src/PayLink.Api/Events/RabbitMq.cs. When a payment completes, fails or is processing, EventPaymentNotifier publishes a PaymentEvent and returns at once. A consumer receives it and sends the SMS and push. We do not send the SMS inside the payment request, because a slow or broken SMS provider would slow down or fail a payment that already succeeded. Messages are published as persistent, so a RabbitMQ restart does not lose them. Reconciliation uses a second queue: uploading a settlement file publishes ReconciliationRequested. If the receiver crashes in the middle, [check]. If no RabbitMQ is configured, Program.cs falls back to InProcessEventBus."

[check] the crash answer: if BasicAck runs only after the work succeeds, RabbitMQ redelivers the message, so it is not lost. If the consumer acks first, a crash loses the event. Say whichever is true, and mention the notification retry as the second safety net. Also, Publish is fire and forget (_ = SendAsync), so a message can be lost if the broker is down at that moment. That is an honest limitation.

SMS provider down (Q3)

"The payment completes first, and the status stays Completed. EventPaymentNotifier publishes an event. The notification consumer calls the SMS sender, which fails. NotificationRetryService retries it three times after the first attempt, then marks the notification Undelivered, and support can see it through the admin notifications endpoint. The payment is never undone, because a failed SMS has nothing to do with the money."

Pipeline and deployment (Q4)

"On every push the pipeline builds, lints, runs all tests, reports coverage and builds the images. On main it also pushes the image tagged with the commit, starts the stack with Docker Compose, and checks /health up to 30 times. If the check passes, it tags that image stable. If it fails, it pulls the last stable image and starts it again with --force-recreate, which is the rollback. It is in .github/workflows/ci.yml, around lines 110 to 117."

"A teammate pushes code that breaks one test."

"The test step fails and the run turns red, with the failing test name in the log. The pull request cannot be merged until it is green. GitHub did not enforce branch protection on our free plan, so we agreed by team rule to merge only green pull requests. The fix is to correct the code in the same branch, or revert the pull request."

"A deploy on main starts but the app does not come up."

"The health check never returns healthy, so the step fails after 30 attempts, and the rollback starts the last stable image. To get back by hand, I would revert the merge commit and push, or run the stable image."

An AI answer you fixed (Q5)

Use your own log entry, the one you really lived. For example, entry 8:

"I asked the AI for the EF Core setup for PostgreSQL, and it gave me commands that install the newest packages. That was version 11, and my project targets .NET 10. NuGet refused it with error NU1202, 'not compatible with net10.0'. I found out by reading the error. I fixed it by installing version 10.0.0 of the Npgsql package, the Design package and the dotnet-ef tool."

Or entry 11: the AI guessed that AddFeeConfiguration was an empty migration. I checked with Select-String "CreateTable", found it creates the fee tables, and removed the duplicate tables from AddPayments
