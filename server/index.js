const express = require('express');
const app = express();
const port = 3000;


app.get('/grid', (req, res) => {
    const content = [
        {
            "shortID": "0x14B7",
            "role": "F",
            "longID": "0x000454",
            "cellSize": 6,
            "hwVersion": "",
            "swVersion": "",
            "modelString": "",
            "coordX": 10.2,
            "coordY": 6.22,
            "coordZ": 1,
            "lastConnectionEstablished": 1677854874,
            "lastConnectionLost": 1677863843,
            "connectionStatus": 0
        },
        {
            "shortID": "0x0FA6",
            "role": "E",
            "longID": "0x000475",
            "cellSize": 6,
            "hwVersion": "3.5",
            "swVersion": "2.1.3-3a74d9c",
            "modelString": "KA4D37UEW",
            "coordX": 0,
            "coordY": 7,
            "coordZ": 1,
            "lastConnectionEstablished": 1701778656,
            "lastConnectionLost": 0,
            "connectionStatus": 3
        },
        {
            "shortID": "0x18B1",
            "role": "D",
            "longID": "0x000488",
            "cellSize": 6,
            "hwVersion": "3.5",
            "swVersion": "2.1.3-3a74d9c",
            "modelString": "KA4D37UEW",
            "coordX": -6,
            "coordY": 0,
            "coordZ": 0,
            "lastConnectionEstablished": 1701778660,
            "lastConnectionLost": 0,
            "connectionStatus": 3
        },
        {
            "shortID": "0x14B4",
            "role": "C",
            "longID": "0x000452",
            "cellSize": 6,
            "hwVersion": "3.5",
            "swVersion": "2.1.3-3a74d9c",
            "modelString": "KA4D37UEW",
            "coordX": -11,
            "coordY": 5,
            "coordZ": 1,
            "lastConnectionEstablished": 1701779174,
            "lastConnectionLost": 0,
            "connectionStatus": 3
        },
        {
            "shortID": "0x207D",
            "role": "B",
            "longID": "0x000496",
            "cellSize": 6,
            "hwVersion": "",
            "swVersion": "",
            "modelString": "",
            "coordX": 0,
            "coordY": 0,
            "coordZ": 0,
            "lastConnectionEstablished": 1624982626,
            "lastConnectionLost": 1625031005,
            "connectionStatus": 0
        },
        {
            "shortID": "0x14BE",
            "role": "A",
            "longID": "0x000449",
            "cellSize": 6,
            "hwVersion": "3.5",
            "swVersion": "2.1.3-3a74d9c",
            "modelString": "KA4D37UEW",
            "coordX": 0,
            "coordY": 0,
            "coordZ": 0,
            "lastConnectionEstablished": 1701778666,
            "lastConnectionLost": 0,
            "connectionStatus": 3
        }
    ]
    res.send(content);
});


app.get('/tag', (req, res) => {
    const content =
    [
        {
            "tagID": "0x0006B0",
            "alias": "",
            "positioningMode": "2D",
            "fixedHeight": "1.00",
            "highUpdateInterval": "250",
            "lowUpdateInterval": "1000",
            "useDynamicUpdate": true,
            "currentRate": "high",
            "lastSeen": 1677859033,
            "current": 1701784471,
            "connectionStatus": 1,
            "battery": "100%",
            "coordX": 0.19,
            "coordY": -3.5,
            "coordZ": 1
        },
        {
            "tagID": "0x0006B9",
            "alias": "",
            "positioningMode": "2D",
            "fixedHeight": "1.00",
            "highUpdateInterval": "250",
            "lowUpdateInterval": "1000",
            "useDynamicUpdate": true,
            "currentRate": "high",
            "lastSeen": 1677858173,
            "current": 1701784471,
            "connectionStatus": 0,
            "battery": "100%",
            "coordX": -4.44,
            "coordY": -7.11,
            "coordZ": 1
        },
        {
            "tagID": "0x0006D4",
            "alias": "",
            "positioningMode": "2D",
            "fixedHeight": "1.00",
            "highUpdateInterval": "250",
            "lowUpdateInterval": "1000",
            "useDynamicUpdate": true,
            "currentRate": "high",
            "lastSeen": 1677858179,
            "current": 1701784471,
            "connectionStatus": 1,
            "battery": "100%",
            "coordX": -4.88,
            "coordY": -8.79,
            "coordZ": 1
        },
        {
            "tagID": "0x0007DF",
            "alias": "",
            "positioningMode": "2D",
            "fixedHeight": "1.00",
            "highUpdateInterval": "250",
            "lowUpdateInterval": "1000",
            "useDynamicUpdate": true,
            "currentRate": "high",
            "lastSeen": 1677858179,
            "current": 1701784471,
            "connectionStatus": 1,
            "battery": "100%",
            "coordX": -5.08,
            "coordY": -7.71,
            "coordZ": 1
        },
        {
            "tagID": "0x00080B",
            "alias": "",
            "positioningMode": "2D",
            "fixedHeight": "1.00",
            "highUpdateInterval": "250",
            "lowUpdateInterval": "1000",
            "useDynamicUpdate": true,
            "currentRate": "high",
            "lastSeen": 1677859024,
            "current": 1701784471,
            "connectionStatus": 1,
            "battery": "100%",
            "coordX": -0.03,
            "coordY": -4.23,
            "coordZ": 1
        },
        {
            "tagID": "0x000829",
            "alias": "",
            "positioningMode": "2D",
            "fixedHeight": "1.00",
            "highUpdateInterval": "250",
            "lowUpdateInterval": "1000",
            "useDynamicUpdate": true,
            "currentRate": "high",
            "lastSeen": 1677858175,
            "current": 1701784471,
            "connectionStatus": 1,
            "battery": "100%",
            "coordX": -4.04,
            "coordY": -7.98,
            "coordZ": 1
        },
        {
            "tagID": "0x00085B",
            "alias": "",
            "positioningMode": "2D",
            "fixedHeight": "1.00",
            "highUpdateInterval": "250",
            "lowUpdateInterval": "1000",
            "useDynamicUpdate": true,
            "currentRate": "high",
            "lastSeen": 1677858176,
            "current": 1701784471,
            "connectionStatus": 1,
            "battery": "100%",
            "coordX": -4.16,
            "coordY": -7.3,
            "coordZ": 1
        },
        {
            "tagID": "0x0007D7",
            "alias": "",
            "positioningMode": "2D",
            "fixedHeight": "1.00",
            "highUpdateInterval": "250",
            "lowUpdateInterval": "1000",
            "useDynamicUpdate": true,
            "currentRate": "low",
            "lastSeen": 1701784470,
            "current": 1701784471,
            "connectionStatus": 1,
            "battery": "90%",
            "coordX": -6.71,
            "coordY": 1.29,
            "coordZ": 0.98
        }
    ]
  res.send(content);
});

app.listen(port, () => {
    console.log(`Server listening at http://localhost:${port}`);
});   