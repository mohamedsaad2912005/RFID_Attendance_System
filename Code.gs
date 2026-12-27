var ss = SpreadsheetApp.openById("YOUR_SHEET_ID");
var sheet = ss.getSheetByName('Sheet1');
var timezone = "Africa/Cairo";
var VIEW_KEY = "YOUR_KEY";

function doGet(e) {
  var p = (e && e.parameter) || {};

  // فتح الداشبورد: .../exec?key=YOUR_KEY
  if (!p.name) {
    if (p.key !== VIEW_KEY) return ContentService.createTextOutput("ERROR");
    var page = HtmlService.createTemplateFromFile("Dashboard");
    page.key = VIEW_KEY;
    return page.evaluate()
      .setTitle("RFID Attendance")
      .addMetaTag("viewport", "width=device-width, initial-scale=1");
  }

  // تسجيل الحضور (نفس الكود القديم)
  var name = p.name.trim();
  name = name.charAt(0).toUpperCase() + name.slice(1).toLowerCase();

  var now = new Date();
  var todayDate = Utilities.formatDate(now, timezone, "dd/MM/yyyy");
  var currentTime = Utilities.formatDate(now, timezone, "HH:mm:ss");
  var status = "IN";
  var rows = readRows();

  for (var i = rows.length - 1; i >= 0; i--) {
    if (rows[i][0].trim().toLowerCase() === name.toLowerCase() && rows[i][1].trim() === todayDate) {
      status = rows[i][3].trim().toUpperCase() === "IN" ? "OUT" : "IN";
      break;
    }
  }

  sheet.appendRow([name, todayDate, currentTime, status]);
  return ContentService.createTextOutput(status + " Marked");
}

function readRows() {
  var last = sheet.getLastRow();
  return last > 1 ? sheet.getRange(2, 1, last - 1, 4).getDisplayValues() : [];
}

// الداشبورد بتنادي الدالة دي
function getData(key) {
  if (key !== VIEW_KEY) throw new Error("Wrong key");
  return readRows();
}
