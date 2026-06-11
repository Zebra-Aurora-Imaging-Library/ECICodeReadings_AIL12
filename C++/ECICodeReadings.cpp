///////////////////////////////////////////////////////////////////////////////
// Aurora Imaging Library
// Filename:    ECICodeReadings.cpp
//
// Description: This program contains examples of code reading operations for 2D code types
//              with an Extended Channel Interpretation (ECI) encoding.
//              See the PrintHeader() function below for detailed description.
//
// © 1992-2026 Zebra Technologies Corp. and/or its affiliates
// All Rights Reserved
///////////////////////////////////////////////////////////////////////////////

#include <AIL.h>

///***************************************************************************
// Example description.
///***************************************************************************
void PrintHeader()
   {
   MosPrintf(AIL_TEXT("[EXAMPLE NAME]\n")
             AIL_TEXT("ECICodeReadings\n\n")

             AIL_TEXT("[SYNOPSIS]\n")
             AIL_TEXT("This program corrects examples of code reading operations for 2D\n")
             AIL_TEXT("code types with an Extended Channel Interpretation (ECI) encoding.\n\n")

             AIL_TEXT("[MODULES USED]\n")
             AIL_TEXT("Modules used: application, system, display, buffer,\n")
             AIL_TEXT("graphic, code.\n\n"));

   MosPrintf(AIL_TEXT("Press any key to continue.\n\n"));
   MosGetch();
   }



//****************************************
//* CODE Character Set ECIs declarations
//****************************************

const AIL_INT CodeECINumber = 2;

static AIL_CONST_TEXT_PTR CodeECIFilename[CodeECINumber] =
   {
   M_IMAGE_PATH AIL_TEXT("VariousCodeReadings/ECIQRCode.mim"),
   M_IMAGE_PATH AIL_TEXT("VariousCodeReadings/ECIAztecCode.mim")
   };

void CodeECI(AIL_CONST_TEXT_PTR SrcFilename,
             AIL_INT CodeType,
             AIL_ID AilSystem,
             AIL_ID AilDisplay);


//************************************
// Utility sub-functions declarations
//************************************

void AllocDisplayImage(AIL_ID AilSystem,
                       AIL_ID AilSrcImage,
                       AIL_ID AilDisplay,
                       AIL_ID& AilDispProcImage,
                       AIL_ID& AilOverlayImage);

void RetrieveAndDrawCode(AIL_ID     AilCodeResult,
                         AIL_ID     AilDisplay,
                         AIL_ID     AilOverlayImage,
                         AIL_DOUBLE DrawPosX,
                         AIL_DOUBLE DrawPosY,
                         bool       DrawBox,
                         bool       DrawCode);

//*****************************************************************************
// Main
//*****************************************************************************
int MosMain(void)
   {
   // Allocate the objects.
   AIL_ID AilApplication = MappAlloc(M_NULL, M_DEFAULT, M_NULL);
   AIL_ID AilSystem      = MsysAlloc(M_DEFAULT, M_SYSTEM_HOST, M_DEFAULT, M_DEFAULT, M_NULL);
   AIL_ID AilDisplay     = MdispAlloc(AilSystem, M_DEFAULT, AIL_TEXT("M_DEFAULT"), M_WINDOWED, M_NULL);

   // Print Header.
   PrintHeader();

   //**************************
   // CODE Character Set ECIs
   //**************************
   MgraFont(M_DEFAULT, M_FONT_DEFAULT_TTF);
   MgraControl(M_DEFAULT, M_FONT_SIZE, 10);

   for (AIL_INT ii = 0; ii < CodeECINumber; ii++)
      {
      CodeECI(CodeECIFilename[ii], (ii == 0) ? M_QRCODE : M_AZTEC, AilSystem, AilDisplay);
      }

   // Free other allocations.
   MdispFree(AilDisplay);
   MsysFree(AilSystem);
   MappFree(AilApplication);

   return 0;
   }


void CodeECI(AIL_CONST_TEXT_PTR SrcFilename,
             AIL_INT CodeType,
             AIL_ID AilSystem,
             AIL_ID AilDisplay)
   {
   MosPrintf(AIL_TEXT("In this example, a bar code with an Extended Channel Interpretation (ECI) is read.\n\n"));

   // Restore the image.
   AIL_ID AilSrcImage = MbufRestore(SrcFilename, AilSystem, M_NULL);

   // Allocate a display image.
   AIL_ID AilDispProcImage,         // Display and destination buffer.
          AilOverlayImage;          // Overlay buffer.
   AllocDisplayImage(AilSystem, AilSrcImage, AilDisplay, AilDispProcImage, AilOverlayImage);

   MosPrintf(AIL_TEXT("Press any key to continue.\n\n"));
   MosGetch();

   // Retrieve image info.
   AIL_INT SizeX;
   MbufInquire(AilSrcImage, M_SIZE_X, &SizeX);

   // Allocate a code context.
   AIL_ID AilCodeContext = McodeAlloc(AilSystem, M_DEFAULT, M_IMPROVED_RECOGNITION, M_NULL);

   // Allocate a code result.
   AIL_ID AilCodeResult = McodeAllocResult(AilSystem, M_DEFAULT, M_NULL);

   // Add a code model.
   AIL_ID AilCodeModel = McodeModel(AilCodeContext, M_ADD, CodeType, M_NULL, M_DEFAULT, M_NULL);

   MosPrintf(AIL_TEXT("The string result is displayed in ECI format.\n\n"));

   // Read the code and display the result.
   McodeRead(AilCodeContext, AilDispProcImage, AilCodeResult);
   RetrieveAndDrawCode(AilCodeResult, AilDisplay, AilOverlayImage, 0.5*SizeX, 10, true, true);

   MosPrintf(AIL_TEXT("Press any key to continue.\n\n"));
   MosGetch();

   // Enable the raw data string format.
   McodeControl(AilCodeResult, M_STRING_FORMAT, M_RAW_DATA);

   MdispControl(AilDisplay, M_OVERLAY_CLEAR, M_DEFAULT);

   MosPrintf(AIL_TEXT("This is the same string result, but displayed in raw data format.\n\n"));

   // Display the result.
   RetrieveAndDrawCode(AilCodeResult, AilDisplay, AilOverlayImage, 0.5*SizeX, 10, true, true);

   MosPrintf(AIL_TEXT("Press any key to continue.\n\n"));
   MosGetch();

   // Release the allocated objects.
   MbufFree(AilSrcImage);
   MbufFree(AilDispProcImage);
   McodeFree(AilCodeContext);
   McodeFree(AilCodeResult);
   }


//************************************
// Utility sub-functions definitions
//************************************

void RetrieveAndDrawCode(  AIL_ID     AilCodeResult,
                           AIL_ID     AilDisplay,
                           AIL_ID     AilOverlayImage,
                           AIL_DOUBLE DrawPosX,
                           AIL_DOUBLE DrawPosY,
                           bool       DrawBox,
                           bool       DrawCode)
   {
   const AIL_INT DispOffsetY = 30;

   // Get decoding status.
   AIL_INT ReadStatus;
   McodeGetResult(AilCodeResult, M_GENERAL, M_GENERAL, M_STATUS + M_TYPE_AIL_INT, &ReadStatus);

   // Check if the decode operation was successful.
   if (ReadStatus == M_STATUS_READ_OK)
      {
      // Get decoded string.
      AIL_STRING ResultString;
      McodeGetResult(AilCodeResult, 0, M_GENERAL, M_STRING, ResultString);

      AIL_INT ECIFlag;
      McodeGetResult(AilCodeResult, 0, M_GENERAL, M_IS_ECI + M_TYPE_AIL_INT, &ECIFlag);

      if (ECIFlag == M_FALSE)
         {
         // Replace non printable characters with space.
         AIL_INT ii;
         for (ii = 0; ResultString[ii] != AIL_TEXT('\0'); ii++)
            {
            if ((ResultString[ii] < AIL_TEXT('0')) || (ResultString[ii] > AIL_TEXT('z')))
               ResultString[ii] = AIL_TEXT(' ');
            }
         }

      // Add prefix to the string.
      AIL_STRING PrefixString = AIL_TEXT("Read code: ");
      AIL_STRING OutputString = PrefixString + ResultString;

      // Draw read string.
      MgraControl(M_DEFAULT, M_COLOR, M_COLOR_CYAN);
      MgraControl(M_DEFAULT, M_BACKCOLOR, M_COLOR_GRAY);
      MgraControl(M_DEFAULT, M_TEXT_ALIGN_HORIZONTAL, M_CENTER);
      MgraText(M_DEFAULT, AilOverlayImage, DrawPosX, DrawPosY, OutputString);

      if (McodeInquire(AilCodeResult, M_STRING_FORMAT, M_NULL) == M_RAW_DATA)
         OutputString = AIL_TEXT("(Format: RAW)");
      else
         OutputString = AIL_TEXT("(Format: ECI)");

      MgraText(M_DEFAULT, AilOverlayImage, DrawPosX, DrawPosY + 20, OutputString);

      // Draw a box around the code.
      if (DrawBox)
         {
         MgraControl(M_DEFAULT, M_COLOR, M_COLOR_GREEN);
         McodeDraw(M_DEFAULT, AilCodeResult, AilOverlayImage, M_DRAW_BOX, 0, M_GENERAL, M_DEFAULT);
         }

      if (DrawCode)
         {
         MgraControl(M_DEFAULT, M_COLOR, M_COLOR_RED);
         McodeDraw(M_DEFAULT, AilCodeResult, AilOverlayImage, M_DRAW_CODE, 0, M_GENERAL, M_DEFAULT);
         }

      // Retrieve basic results.
      AIL_DOUBLE PositionX, PositionY, SizeX, SizeY;
      McodeGetResult(AilCodeResult, 0, M_GENERAL, M_POSITION_X, &PositionX);
      McodeGetResult(AilCodeResult, 0, M_GENERAL, M_POSITION_X, &PositionY);
      McodeGetResult(AilCodeResult, 0, M_GENERAL, M_SIZE_X, &SizeX);
      McodeGetResult(AilCodeResult, 0, M_GENERAL, M_SIZE_Y, &SizeY);

      MosPrintf(AIL_TEXT("Reading was successful.\n\n"));
      MosPrintf(AIL_TEXT(" - Position: (%.2f, %.2f)\n"), PositionX, PositionY);
      MosPrintf(AIL_TEXT(" - Dimensions: (%.2f x %.2f)\n\n"), SizeX, SizeY);
      }
   else
      {
      MosPrintf(AIL_TEXT("Code read operation failed.\n\n"));
      }
   }

void AllocDisplayImage(AIL_ID AilSystem,
                       AIL_ID AilSrcImage,
                       AIL_ID AilDisplay,
                       AIL_ID& AilDispProcImage,
                       AIL_ID& AilOverlayImage)
   {
   // Retrieve the source image size.
   AIL_INT SrcSizeX, SrcSizeY;
   MbufInquire(AilSrcImage, M_SIZE_X, &SrcSizeX);
   MbufInquire(AilSrcImage, M_SIZE_Y, &SrcSizeY);

   // Allocate the display image.
   MbufAlloc2d(AilSystem, 
               SrcSizeX,
               SrcSizeY,
               8L+M_UNSIGNED,
               M_IMAGE+M_PROC+M_DISP,
               &AilDispProcImage);

   MbufCopy(AilSrcImage, AilDispProcImage);

   // Display the image buffer.
   MdispSelect(AilDisplay, AilDispProcImage);

   // Prepare for overlay annotations.
   MdispControl(AilDisplay, M_OVERLAY, M_ENABLE);
   MdispInquire(AilDisplay, M_OVERLAY_ID, &AilOverlayImage);
   MdispControl(AilDisplay, M_OVERLAY_CLEAR, M_DEFAULT);
   }
