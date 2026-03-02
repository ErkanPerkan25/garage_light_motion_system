// Database Paths
var dataDatePath = 'UsersData/date';
var dataTimePath = 'UsersData/time';

// Get a database reference 
const databaseDate = database.ref(dataDatePath);
const databaseTime = database.ref(dataTimePath);

// Variables to save database current values
var dateReading;
var timeReading;

// Attach an asynchronous callback to read the data
databaseDate.on('value', (snapshot) => {
  dateReading = snapshot.val();
  console.log(dateReading);
  document.getElementById("date").innerHTML = dateReading;
}, (errorObject) => {
  console.log('The read failed: ' + errorObject.name);
});

databaseTime.on('value', (snapshot) => {
  timeReading = snapshot.val();
  console.log(timeReading);
  document.getElementById("time").innerHTML = timeReading;
}, (errorObject) => {
  console.log('The read failed: ' + errorObject.name);
});
