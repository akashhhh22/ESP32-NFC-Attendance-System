var ss = SpreadsheetApp.openById('YOUR_GOOGLE_SHEET_ID_HERE');
var sheet = ss.getSheetByName('Sheet1');
var timezone = "Asia/Kolkata";

function doGet(e){
  Logger.log( JSON.stringify(e) );
  if (e.parameter == 'undefined') {
    return ContentService.createTextOutput("Received data is undefined");
  }
  var Curr_Date = new Date();
  var Curr_Date_IN = Utilities.formatDate(Curr_Date, timezone, 'yyyy-MM-dd');
  var Curr_Time = Utilities.formatDate(Curr_Date, timezone, 'HH:mm:ss');
  var name = stripQuotes(e.parameters.name);
  var nextRow = sheet.getLastRow() + 1;
  sheet.getRange("A" + nextRow).setValue(name);
  sheet.getRange("B" + nextRow).setValue(Curr_Date_IN);
  sheet.getRange("C" + nextRow).setValue(Curr_Time);
  
  return ContentService.createTextOutput("Card holder name is stored in column A");
}

function stripQuotes( value ) {
  return value.toString().replace(/^["']|['"]$/g, "");
}
