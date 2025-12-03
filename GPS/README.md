
author " lehuubao" -2023
this poject using module GPS neo 7, and esp8266
Used the get  method instead of post ; the program only starts running when the website opened.
code ussing for googlesheet:
"

function doGet(e){
Logger.log( JSON.stringify(e) );
var result = 'Ok';
var sheet_id = '********************************************';
var sheet = SpreadsheetApp.openById(sheet_id).getActiveSheet();
Logger.log(sheet.getLastRow());

if( e.parameter.getdata == "10010011010011"){
var a = ['A','C','D','E','F'];
var b = [];
for(as in a){
            var data = SpreadsheetApp
            .getActive()
            .getSheetByName('data')
            .getRange(a[as] + sheet.getLastRow())
            .getValue();

  b[as] = data;
            }

  Logger.log( b );
  
  return ContentService.createTextOutput(b); }
else if(e.parameter.value1 ) {

            var newRow = sheet.getLastRow() + 1; 
            var rowData = [];
            var Curr_Date = new Date(); 
            rowData[0] = Curr_Date; 
            var Curr_Time = Utilities.formatDate(Curr_Date, "Asia/Ho_Chi_Minh", 'HH:mm:ss');
            rowData[1] = Curr_Time; 
            for (var param in e.parameter)
                {
                    var value = e.parameter[param];
                    switch (param) 
                    {
                    case 'value1':
                    rowData[2] = value1; 
                    break;
                    case 'value2':
                    rowData[3] = value2; 
                    break;
                 //   case 'value3':
                 //   rowData[4] = "lehuubao"; 
                 //   break;
                 //   case 'value4':
                 //   rowData[5] = "am20"; 
                 //   break;
                  }
                }
              Logger.log(JSON.stringify(rowData));
              var newRange = sheet.getRange(newRow, 1, 1, rowData.length);
              newRange.setValues([rowData]);
              return ContentService.createTextOutput("200");
          }
}
"