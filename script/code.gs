const ID_LOG_ABSEN = '';
const ID_DATA_MASTER = '';

const TIME_ZONE = 'Asia/Jakarta';
const NAMA_SHEET_MASTER = 'Data';

function doGet(e) {
  var kunci = LockService.getScriptLock();
  kunci.tryLock(2000);

  try {
    var rfid_uid = e.parameter.rfid_uid;
    if (!rfid_uid) throw new Error('UID gak bisa');

    var dataMasterSheet = SpreadsheetApp.openById(ID_DATA_MASTER).getSheetByName(NAMA_SHEET_MASTER);
    var dataMaster = dataMasterSheet.getDataRange().getValues();

    var baris = null;
    for (var i = 1; i < dataMaster.length; i++) {
      if (dataMaster[i][0] == rfid_uid) {
        baris = dataMaster [i];
        break;
      }
    }

    if (!baris) {
      return ContentService.createTextOutput("Error! Kartu tidak terdaftar.");
    }
  
    var uid = baris[0];
    var nama = baris[1];
    var nim = baris[2];
    var kelas = baris[3];

    var logSheet = SpreadsheetApp.openById(ID_LOG_ABSEN).getSheetByName('Minggu 1');

    var tanggal = Utilities.formatDate(new Date(), TIME_ZONE, "dd-MM-yyyy");
    var waktu = Utilities.formatDate(new Date(), TIME_ZONE, 'HH:mm:ss');

    var barisData = [tanggal, waktu, uid, nama, nim, kelas];

    logSheet.appendRow(barisData);

    return ContentService.createTextOutput("ABSENSI SUKSES").setMimeType(ContentService.MimeType.TEXT);

  } catch (error){
    return ContentService.createTextOutput("Error server " + error.message);
  } finally {
    kunci.releaseLock();
  }
}