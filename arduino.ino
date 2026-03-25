<!--html + css layout-->
<html lang="pt-br">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Relâmpago Barquinhos</title>
    <style>
        body {
            font-family: 'Arial', sans-serif;
            background-color: #1C1C1C;
            margin: 0;
            padding: 20px;
            color: #FFFAFA;
            display: flex;
            flex-direction: column;
            align-items: center;
            min-height: 100vh;
        }
        
        .container {
            background: #000;
            border: 2px solid;
            margin: 1rem;
            padding: 1rem;
            border-radius: 8px;
            text-align: center;
            width: 90%;
            max-width: 800px;
            box-shadow: 0 0 15px rgba(0, 255, 0, 0.2);
        }
        
        .radar-container {
            border-color: #00FF00;
        }
        
        .gps-container {
            border-color: #1E90FF;
            position: relative;
            overflow: hidden;
        }
        
        .motor-container {
            border-color: #FF4500;
        }
        
        .eletrica-container {
            border-color: #9370DB;
        }

        h1, h2 {
            color: #EAFAE3;
            text-align: center;
        }
        
        h2 {
            color: inherit;
            border-bottom: 1px solid;
            padding-bottom: 8px;
        }
        
        #radarCanvas {
            background-color: #000;
            border: 1px solid #00FF00;
            border-radius: 8px;
            width: 100%;
            aspect-ratio: 2 / 1;
            image-rendering: -moz-crisp-edges;
            image-rendering: -webkit-optimize-contrast;
            image-rendering: pixelated;
            image-rendering: crisp-edges;
        }
        
        .sensor-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(150px, 1fr));
            gap: 8px;
            margin-top: 10px;
        }
        
        .sensor-data {
            background-color: rgba(0, 0, 0, 0.3);
            padding: 8px;
            border-radius: 5px;
            display: flex;
            justify-content: space-between;
            border-left: 4px solid;
            transition: all 0.3s ease;
        }
        
        .sensor-data:hover {
            background-color: rgba(0, 0, 0, 0.5);
            transform: scale(1.02);
        }
        
        .sensor-label {
            font-weight: bold;
        }
        
        .sensor-value {
            font-family: 'Courier New', monospace;
        }
        
        #connectBtn {
            background-color: #00FF00;
            color: #000;
            border: none;
            padding: 10px 20px;
            margin: 10px;
            font-weight: bold;
            cursor: pointer;
            border-radius: 5px;
            font-size: 16px;
            transition: all 0.3s ease;
            box-shadow: 0 0 10px rgba(0, 255, 0, 0.5);
        }
        
        #connectBtn:hover {
            background-color: #00CC00;
            transform: scale(1.05);
        }
        
        #simulateBtn {
            background-color: #1E90FF;
            color: #000;
            border: none;
            padding: 10px 20px;
            margin: 10px;
            font-weight: bold;
            cursor: pointer;
            border-radius: 5px;
            font-size: 16px;
            transition: all 0.3s ease;
            box-shadow: 0 0 10px rgba(30, 144, 255, 0.5);
        }
        
        #simulateBtn:hover {
            background-color: #006400;
            transform: scale(1.05);
        }
        
        .gps-display {
            height: 180px;
            display: flex;
            align-items: center;
            justify-content: center;
            position: relative;
            overflow: hidden;
            border-radius: 5px;
            background: linear-gradient(135deg, rgba(30, 144, 255, 0.1) 0%, rgba(0, 0, 0, 0.5) 100%);
        }
        
        .tugboat-image {
            width: 80%;
            height: 80%;
            opacity: 0.7;
            position: absolute;
            object-fit: contain;
            filter: drop-shadow(0 0 10px rgba(30, 144, 255, 0.7));
            transition: transform 0.5s ease;
            transform-origin: center bottom;
        }
        
        .water-line {
            position: absolute;
            bottom: 30%;
            width: 100%;
            height: 2px;
            background: linear-gradient(90deg, rgba(30, 144, 255, 0) 0%, rgba(30, 144, 255, 0.8) 50%, rgba(30, 144, 255, 0) 100%);
            z-index: 3;
        }
        
        .gps-data-overlay {
            position: relative;
            z-index: 2;
            text-align: right;
            width: 100%;
            padding: 20px;
            background: rgba(0, 0, 0, 0.5);
            border-radius: 5px;
        }
        
        .gps-coord {
            margin-bottom: 8px;
            font-family: 'Courier New', monospace;
        }
        
        .coord-label {
            color: #ADD8E6;
            margin-right: 10px;
            font-weight: bold;
        }
        
        .coord-value {
            color: #FFFFFF;
            letter-spacing: 1px;
            text-shadow: 0 0 5px rgba(173, 216, 230, 0.7);
        }
        
        .gps-speed-container {
            display: flex;
            justify-content: flex-end;
            align-items: center;
            margin-top: 15px;
            padding-top: 10px;
            border-top: 1px solid rgba(30, 144, 255, 0.5);
            gap: 20px;
        }
        
        .gps-speed {
            display: flex;
            align-items: baseline;
        }
        
        .acceleration-display {
            display: flex;
            align-items: baseline;
        }
        
        .speed-value {
            color: #1E90FF;
            font-size: 28px;
            font-weight: bold;
            margin-right: 5px;
            text-shadow: 0 0 8px rgba(30, 144, 255, 0.7);
        }
        
        .acceleration-value {
            color: #1E90FF;
            font-size: 28px;
            font-weight: bold;
            margin-right: 5px;
            font-family: 'Courier New', monospace;
        }
        
        .speed-unit {
            color: #ADD8E6;
            font-size: 16px;
        }
        
        .status-indicator {
            width: 12px;
            height: 12px;
            border-radius: 50%;
            display: inline-block;
            margin-right: 5px;
            box-shadow: 0 0 5px currentColor;
        }
        
        .status-good {
            background-color: #00FF00;
        }
        
        .status-warning {
            background-color: #FFFF00;
        }
        
        .status-danger {
            background-color: #FF0000;
        }
        
        .highlight {
            animation: pulse 2s infinite;
        }
        
        @keyframes pulse {
            0% { text-shadow: 0 0 5px currentColor; }
            50% { text-shadow: 0 0 15px currentColor; }
            100% { text-shadow: 0 0 5px currentColor; }
        }

        .gauge-container {
            display: flex;
            justify-content: space-around;
            margin-top: 20px;
            flex-wrap: wrap;
        }
        
        .gauge {
            width: 100px;
            height: 100px;
            position: relative;
            margin: 5px;
        }
        
        .gauge-circle {
            width: 100%;
            height: 100%;
            border-radius: 50%;
            position: relative;
            overflow: hidden;
            background: #111;
            border: 3px solid #333;
        }
        
        .gauge-title {
            position: absolute;
            top: 10px;
            width: 100%;
            text-align: center;
            font-weight: bold;
            color: #FFF;
        }
        
        .gauge-value {
            position: absolute;
            top: 50%;
            left: 50%;
            transform: translate(-50%, -50%);
            font-size: 20px;
            font-weight: bold;
            color: #FFF;
            text-shadow: 0 0 5px rgba(0,0,0,0.7);
        }
        
        .gauge-unit {
            position: absolute;
            top: 65%;
            width: 100%;
            text-align: center;
            font-size: 14px;
            color: #AAA;
        }

        .object-label {
            position: absolute;
            font-family: 'Courier New', monospace;
            font-size: 10px;
            color: white;
            background: rgba(0, 0, 0, 0.7);
            padding: 2px 4px;
            border-radius: 3px;
            pointer-events: none;
            white-space: nowrap;
        }
        
        .gps-data-overlay {
            z-index: 1;
            text-align: right;
            width: 100%;
            padding: 20px;
            background: rgba(0, 0, 0, 0.5);
            border-radius: 5px;
        }

        .gps-coord {
            margin-bottom: 8px;
            font-family: 'Courier New', monospace;
            display: flex;
            justify-content: flex-end;
            align-items: center;
        }

        .coord-label {
            color: #ADD8E6;
            margin-right: 10px;
            font-weight: bold;
            white-space: nowrap;
        }

        .coord-value {
            color: #FFFFFF;
            letter-spacing: 1px;
            text-shadow: 0 0 5px rgba(173, 216, 230, 0.7);
            min-width: 80px;
            text-align: left;
        }

        .unit {
            color: #ADD8E6;
            font-size: 0.9em;
            margin-left: 3px;
        }

        .water-line {
            bottom: 25%; /* Ajustado para não interferir com os dados */
            z-index: 3;
        }
    </style>
</head>
<body>
    <h1>Relâmpago Barquinhos</h1>
    
    <div>
        <button id="connectBtn">Conectar Arduino</button>
        <button id="simulateBtn">Simular Dados</button>
    </div>
    
    <div class="container radar-container">
        <h2>Sistema de Detecção</h2>
        <canvas id="radarCanvas"></canvas>
        <div class="sensor-grid">
            <div class="sensor-data" style="border-left-color: #00FF00;">
                <span class="sensor-label">SONAR:</span>
                <span class="sensor-value" id="sonarDistance">--.-- m</span>
            </div>
            <div class="sensor-data" style="border-left-color: #FFFF00;">
                <span class="sensor-label">RADAR:</span>
                <span class="sensor-value" id="radarSpeed">--.-- m/s</span>
            </div>
            <div class="sensor-data" style="border-left-color: #00FFFF;">
                <span class="sensor-label">LIDAR:</span>
                <span class="sensor-value" id="lidarDistance">--.-- m</span>
            </div>
            <div class="sensor-data" style="border-left-color: #FF00FF;">
                <span class="sensor-label">Varredura:</span>
                <span class="sensor-value" id="sweepAngle">0°</span>
            </div>
            <div class="sensor-data" style="border-left-color: #FF6347;">
                <span class="sensor-label">Objetos:</span>
                <span class="sensor-value" id="objectCount">0</span>
            </div>
        </div>
    </div>
    
    <div class="container gps-container">
    <h2>Navegação</h2>
    <div class="gps-display">
        <img class="tugboat-image" id="tugboat" src="https://i.imgur.com/m9t7q1K.jpg" alt="Rebocador">
        <div class="water-line"></div>
        
        <div class="gps-data-overlay">
            <div class="gps-coord">
                <span class="coord-label">LAT:</span>
                <span class="coord-value" id="gpsLat">--.------°</span>
            </div>
            <div class="gps-coord">
                <span class="coord-label">LON:</span>
                <span class="coord-value" id="gpsLon">--.------°</span>
            </div>
            <div class="gps-coord">
                <span class="coord-label">VELOCIDADE:</span>
                <span class="coord-value" id="gpsSpeed">--.- <span class="unit">m/s</span></span>
            </div>
            <div class="gps-coord">
                <span class="coord-label">ACELERAÇÃO:</span>
                <span class="coord-value" id="acceleration">--.-- <span class="unit">m/s²</span></span>
                    </div>
                </div>
            </div>
        </div>
    </div>
    
    <div class="container motor-container">
        <h2>Propulsão</h2>
        <div class="sensor-grid">
            <div class="sensor-data" style="border-left-color: #FF4500;">
                <span class="sensor-label">Tensão Motor:</span>
                <span class="sensor-value" id="motorVolts">--.- V</span>
            </div>
            <div class="sensor-data" style="border-left-color: #FF4500;">
                <span class="sensor-label">Corrente Motor:</span>
                <span class="sensor-value" id="motorAmps">--.- A</span>
            </div>
            <div class="sensor-data" style="border-left-color: #FF4500;">
                <span class="sensor-label">Temp Motor:</span>
                <span class="sensor-value" id="tempMotor">--.- °C</span>
            </div>
        </div>
        
        <div class="gauge-container">
            <div class="gauge">
                <div class="gauge-circle" id="motorGauge">
                    <div class="gauge-title">Motor</div>
                    <div class="gauge-value" id="motorRpm">0</div>
                    <div class="gauge-unit">RPM</div>
                </div>
            </div>
            
            <div class="gauge">
                <div class="gauge-circle" id="heliceLeftGauge">
                    <div class="gauge-title">Hélice Esq</div>
                    <div class="gauge-value" id="heliceLeft">0</div>
                    <div class="gauge-unit">RPM</div>
                </div>
            </div>
            
            <div class="gauge">
                <div class="gauge-circle" id="heliceRightGauge">
                    <div class="gauge-title">Hélice Dir</div>
                    <div class="gauge-value" id="heliceRight">0</div>
                    <div class="gauge-unit">RPM</div>
                </div>
            </div>
        </div>
    </div>

    <div class="container eletrica-container">
        <h2>Sistema Elétrico</h2>
        <div class="sensor-grid">
            <div class="sensor-data" style="border-left-color: #9370DB;">
                <span class="sensor-label">Temp Elétrica:</span>
                <span class="sensor-value" id="tempEletrica">--.- °C</span>
            </div>
            <div class="sensor-data" style="border-left-color: #9370DB;">
                <span class="sensor-label">Umidade:</span>
                <span class="sensor-value" id="umidadeEletrica">--.- %</span>
            </div>
            <div class="sensor-data" style="border-left-color: #9370DB;">
                <span class="sensor-label">Tensão Bateria:</span>
                <span class="sensor-value" id="batVolts">--.- V</span>
            </div>
            <div class="sensor-data" style="border-left-color: #9370DB;">
                <span class="sensor-label">Corrente Bateria:</span>
                <span class="sensor-value" id="batAmps">--.- A</span>
            </div>
            <div class="sensor-data" style="border-left-color: #9370DB;">
                <span class="sensor-label">Magnetômetro:</span>
                <span class="sensor-value" id="magnetometer">--.-- μT</span>
            </div>
        </div>
    </div>

    <script>
        // radar config
        const radar = document.getElementById("radarCanvas");
        const ctx = radar.getContext("2d");
        function initCanvas() {
            radar.width = radar.offsetWidth;
            radar.height = radar.offsetWidth / 2;
            ctx.imageSmoothingEnabled = false;
            ctx.webkitImageSmoothingEnabled = false;
            ctx.mozImageSmoothingEnabled = false;
        }
        
        initCanvas();
        
        const config = {
            maxDistance: 12,
            sonar: { range: 4, fov: 180, color: "#00FF00" },
            radar: { range: 12, width: 6, color: "rgba(255, 255, 0, 0.3)" },
            lidar: { range: 4, width: 6, color: "rgba(0, 255, 255, 0.3)" }
        };

        let sweepAngle = 0;
        let sweepDirection = 1;
        const sweepSpeed = 1.5;
        let lastRenderTime = 0;
        const targetFPS = 30;
        let objectLabels = [];
        let simulationInterval = null;

        let sensorData = {
            sonar: { objects: [] },  // Array de objetos {distance, angle, speed, direction}
            radar: { objects: [] },  // Array de objetos {speed, angle, distance, direction}
            lidar: { objects: [] },  // Array de objetos {distance, angle, speed}
            gps: { latitude: null, longitude: null, speed: null },
            motor: { rpm: null, temp: null, volts: null, amps: null },
            helice: { left: null, right: null },
            eletrica: { temp: null, umid: null, volts: null, amps: null },
            imu: {
                accel: { x: null, y: null, z: null },
                gyro: { x: null, y: null, z: null },
                mag: { magnitude: null }
            }
        };

        // webserial api radar
        window.addEventListener('DOMContentLoaded', () => {
            if ('serial' in navigator) {
                document.getElementById('connectBtn').style.display = 'inline-block';
            } else {
                document.getElementById('connectBtn').style.display = 'none';
            }
            document.getElementById('simulateBtn').style.display = 'inline-block';
        });

        // ajuste layout
        window.addEventListener('resize', () => {
            initCanvas();
        });

        // conect button
        document.getElementById('connectBtn').addEventListener('click', async () => {
            try {
                const port = await navigator.serial.requestPort();
                await port.open({ baudRate: 9600 });
                
                const textDecoder = new TextDecoderStream();
                const readableStreamClosed = port.readable.pipeTo(textDecoder.writable);
                const reader = textDecoder.readable.getReader();
                
                document.getElementById('connectBtn').textContent = 'Conectado!';
                document.getElementById('connectBtn').style.backgroundColor = '#006400';
                document.getElementById('connectBtn').disabled = true;
                
                // simulações
                if (simulationInterval) {
                    clearInterval(simulationInterval);
                    simulationInterval = null;
                    document.getElementById('simulateBtn').textContent = 'Simular Dados';
                    document.getElementById('simulateBtn').style.backgroundColor = '#1E90FF';
                }
                
                let buffer = '';
                while (true) {
                    const { value, done } = await reader.read();
                    if (done) {
                        reader.releaseLock();
                        break;
                    }
                    
                    buffer += value;
                    const lines = buffer.split('\n');
                    
                    for (let i = 0; i < lines.length - 1; i++) {
                        processSensorData(lines[i].trim());
                    }
                    
                    buffer = lines[lines.length - 1];
                }
            } catch (error) {
                console.error('Erro:', error);
                document.getElementById('connectBtn').textContent = 'Erro - Tentar novamente';
                document.getElementById('connectBtn').style.backgroundColor = '#FF0000';
                document.getElementById('connectBtn').disabled = false;
            }
        });

        document.getElementById('simulateBtn').addEventListener('click', () => {
            if (simulationInterval) {
                clearInterval(simulationInterval);
                simulationInterval = null;
                document.getElementById('simulateBtn').textContent = 'Simular Dados';
                document.getElementById('simulateBtn').style.backgroundColor = '#1E90FF';
            } else {
                document.getElementById('simulateBtn').textContent = 'Parar Simulação';
                document.getElementById('simulateBtn').style.backgroundColor = '#FF4500';
                
                generateSimulatedData();
                
                simulationInterval = setInterval(generateSimulatedData, 1000);
            }
        });

        function generateSimulatedData() {
            const baseLat = -23.5 + (Math.random() * 0.01 - 0.005);
            const baseLon = -46.6 + (Math.random() * 0.01 - 0.005);
            const speed = 0.5 + Math.random() * 2.5;
            const acceleration = (Math.random() * 2 - 1).toFixed(2);
            
            const gpsData = `GPS:${baseLat.toFixed(6)},${baseLon.toFixed(6)},${speed.toFixed(2)}`;
            
            const sonarObjects = [];
            const sonarCount = Math.floor(Math.random() * 3) + 1;
            for (let i = 0; i < sonarCount; i++) {
                const distance = 0.5 + Math.random() * 3.5;
                const angle = Math.floor(Math.random() * 180);
                const speed = (Math.random() * 2).toFixed(2);
                const direction = Math.floor(Math.random() * 360);
                sonarObjects.push(`${distance.toFixed(2)},${angle},${speed},${direction}`);
            }
            const sonarData = `SONAR:${sonarObjects.join('|')}`;
            
            const radarObjects = [];
            if (Math.random() > 0.3) { 
                const radarCount = Math.floor(Math.random() * 2) + 1;
                for (let i = 0; i < radarCount; i++) {
                    const speed = (0.5 + Math.random() * 5).toFixed(2);
                    const angle = Math.floor(Math.random() * 180);
                    const distance = (2 + Math.random() * 10).toFixed(2);
                    const direction = Math.floor(Math.random() * 360);
                    radarObjects.push(`${speed},${angle},${distance},${direction}`);
                }
            }
            const radarData = `RADAR:${radarObjects.join('|')}`;
            

            const lidarObjects = [];
            if (Math.random() > 0.2) { 
                const lidarCount = Math.floor(Math.random() * 3) + 1;
                for (let i = 0; i < lidarCount; i++) {
                    const distance = (0.3 + Math.random() * 3.7).toFixed(2);
                    const angle = Math.floor(Math.random() * 180);
                    const speed = (Math.random() * 1.5).toFixed(2);
                    lidarObjects.push(`${distance},${angle},${speed}`);
                }
            }
            const lidarData = `LIDAR:${lidarObjects.join('|')}`;
            
            const motorRpm = Math.floor(800 + Math.random() * 2200);
            const heliceLeft = Math.floor(motorRpm * (0.9 + Math.random() * 0.2));
            const heliceRight = Math.floor(motorRpm * (0.9 + Math.random() * 0.2));
            const motorData = `MOTOR:${motorRpm}`;
            const heliceData = `HELICE:${heliceLeft},${heliceRight}`;
            
            const motorTemp = (40 + (motorRpm / 3000) * 60 + (Math.random() * 10 - 5)).toFixed(1);
            const motorTempData = `TEMP_MOTOR:${motorTemp}`;
            
            const batVolts = (11.5 + Math.random() * 2.5).toFixed(1);
            const batAmps = (5 + Math.random() * 15).toFixed(1);
            const eletricaTemp = (25 + Math.random() * 15).toFixed(1);
            const eletricaUmid = (30 + Math.random() * 50).toFixed(1);
            const bateriaData = `BATERIA:${batVolts},${batAmps}`;
            const tempEletricaData = `TEMP_ELETRICA:${eletricaTemp},${eletricaUmid}`;
            
            const accelX = (Math.random() * 2 - 1).toFixed(2);
            const accelY = (Math.random() * 2 - 1).toFixed(2);
            const accelZ = (9.8 + (Math.random() * 2 - 1) * 0.2).toFixed(2);
            const gyroX = (Math.random() * 10 - 5).toFixed(2);
            const gyroY = (Math.random() * 10 - 5).toFixed(2);
            const gyroZ = (Math.random() * 4 - 2).toFixed(2);
            const accelData = `ACCEL:${accelX},${accelY},${accelZ}`;
            const gyroData = `GYRO:${gyroX},${gyroY},${gyroZ}`;
            
            const mag = (40 + Math.random() * 10).toFixed(2);
            const magData = `MAG:${mag}`;
            
            const motorVolts = (parseFloat(batVolts) - Math.random() * 1.5).toFixed(1);
            const motorAmps = (5 + (motorRpm / 3000) * 15 + (Math.random() * 5 - 2.5)).toFixed(1);
            const motorPowData = `MOTOR_POW:${motorVolts},${motorAmps}`;
            
            const simulatedData = [
                gpsData, sonarData, radarData, lidarData,
                motorData, heliceData, motorTempData,
                bateriaData, tempEletricaData,
                accelData, gyroData, magData,
                motorPowData
            ].join('|');
            
            processSensorData(simulatedData);
        }

        // tentativa de coletar dados dos sensores
        function processSensorData(data) {
            const parts = data.split('|');
            
            parts.forEach(part => {
                if (!part) return;
                
                const [sensor, values] = part.split(':');
                if (!values) return;
                
                switch(sensor) {
                    case 'SONAR':
                        // "dist1,ang1,speed1,dir1|dist2,ang2,speed2,dir2|..."
                        const sonarObjects = values.split('|').map(obj => {
                            const [distance, angle, speed, direction] = obj.split(',');
                            return {
                                distance: parseFloat(distance),
                                angle: parseFloat(angle),
                                speed: parseFloat(speed) || 0,
                                direction: parseFloat(direction) || 0
                            };
                        }).filter(obj => !isNaN(obj.distance) && !isNaN(obj.angle));
                        
                        sensorData.sonar.objects = sonarObjects;
                        updateSonarDisplay();
                        updateObjectCount();
                        break;
                        
                    case 'RADAR':
                        // "speed1,ang1,dist1,dir1|speed2,ang2,dist2,dir2|..."
                        const radarObjects = values.split('|').map(obj => {
                            const [speed, angle, distance, direction] = obj.split(',');
                            return {
                                speed: parseFloat(speed),
                                angle: parseFloat(angle),
                                distance: parseFloat(distance) || 0,
                                direction: parseFloat(direction) || 0
                            };
                        }).filter(obj => !isNaN(obj.speed) && !isNaN(obj.angle));
                        
                        sensorData.radar.objects = radarObjects;
                        updateRadarDisplay();
                        updateObjectCount();
                        break;
                        
                    case 'LIDAR':
                        // "dist1,ang1,speed1|dist2,ang2,speed2|..."
                        const lidarObjects = values.split('|').map(obj => {
                            const [distance, angle, speed] = obj.split(',');
                            return {
                                distance: parseFloat(distance),
                                angle: parseFloat(angle),
                                speed: parseFloat(speed) || 0
                            };
                        }).filter(obj => !isNaN(obj.distance) && !isNaN(obj.angle));
                        
                        sensorData.lidar.objects = lidarObjects;
                        updateLidarDisplay();
                        updateObjectCount();
                        break;
                        
                    case 'GPS':
                        const [lat, lon, spd] = values.split(',');
                        sensorData.gps = {
                            latitude: parseFloat(lat),
                            longitude: parseFloat(lon),
                            speed: parseFloat(spd)
                        };
                        updateGpsDisplay();
                        break;
                        
                    case 'MOTOR':
                        sensorData.motor.rpm = parseInt(values);
                        updateMotorDisplay();
                        updateGauges();
                        break;
                        
                    case 'HELICE':
                        const [left, right] = values.split(',');
                        sensorData.helice = {
                            left: parseInt(left),
                            right: parseInt(right)
                        };
                        updateHeliceDisplay();
                        updateGauges();
                        break;
                        
                    case 'TEMP_MOTOR':
                        sensorData.motor.temp = parseFloat(values);
                        updateMotorTempDisplay();
                        break;
                        
                    case 'TEMP_ELETRICA':
                        const [temp, umid] = values.split(',');
                        sensorData.eletrica = {
                            temp: parseFloat(temp),
                            umid: parseFloat(umid)
                        };
                        updateEletricaDisplay();
                        break;
                        
                    case 'BATERIA':
                        const [batV, batA] = values.split(',');
                        sensorData.eletrica.volts = parseFloat(batV);
                        sensorData.eletrica.amps = parseFloat(batA);
                        updateBateriaDisplay();
                        break;
                        
                    case 'MOTOR_POW':
                        const [motV, motA] = values.split(',');
                        sensorData.motor = {
                            ...sensorData.motor,
                            volts: parseFloat(motV),
                            amps: parseFloat(motA)
                        };
                        updateMotorPowerDisplay();
                        break;

                    case 'ACCEL':
                        const [accX, accY, accZ] = values.split(',');
                        sensorData.imu.accel = {
                            x: parseFloat(accX),
                            y: parseFloat(accY),
                            z: parseFloat(accZ)
                        };
                        updateAccelerationDisplay();
                        break;
                        
                    case 'GYRO':
                        const [gyroX, gyroY, gyroZ] = values.split(',');
                        sensorData.imu.gyro = {
                            x: parseFloat(gyroX),
                            y: parseFloat(gyroY),
                            z: parseFloat(gyroZ)
                        };
                        updateTugboatTilt();
                        break;
                        
                    case 'MAG':
                        sensorData.imu.mag.magnitude = parseFloat(values);
                        updateMagnetometerDisplay();
                        break;
                }
            });
        }

        // atts
        function updateObjectCount() {
            const totalObjects = 
                sensorData.sonar.objects.length + 
                sensorData.radar.objects.length + 
                sensorData.lidar.objects.length;
            
            document.getElementById('objectCount').textContent = totalObjects;
        }

        function updateGauges() {
            // Motor RPM
            const motorRpm = sensorData.motor.rpm || 0;
            document.getElementById("motorRpm").textContent = motorRpm;
            updateGaugeColor("motorGauge", motorRpm, 3000);
            
            // Hélice Esquerda
            const heliceLeft = sensorData.helice.left || 0;
            document.getElementById("heliceLeft").textContent = heliceLeft;
            updateGaugeColor("heliceLeftGauge", heliceLeft, 2000);
            
            // Hélice Direita
            const heliceRight = sensorData.helice.right || 0;
            document.getElementById("heliceRight").textContent = heliceRight;
            updateGaugeColor("heliceRightGauge", heliceRight, 2000);
        }

        function updateGaugeColor(gaugeId, value, max) {
            const gauge = document.getElementById(gaugeId);
            const percentage = Math.min(value / max, 1);
            
            // color layout
            let color;
            if (percentage < 0.5) {
                color = `hsl(50, 100%, ${50 - percentage * 20}%)`; // Amarelo escuro
            } else if (percentage < 0.8) {
                color = `hsl(40, 100%, ${50 - percentage * 15}%)`; // Laranja escuro
            } else {
                color = `hsl(30, 100%, ${50 - percentage * 10}%)`; // Vermelho escuro
            }
            
            gauge.style.background = `conic-gradient(${color} 0% ${percentage * 100}%, #333 ${percentage * 100}% 100%)`;
        }

        // giroscopio + desenho
        function updateTugboatTilt() {
            const tugboat = document.getElementById("tugboat");
            const gyroX = sensorData.imu.gyro.x || 0;
            const gyroY = sensorData.imu.gyro.y || 0;
            
            const tiltX = Math.max(-30, Math.min(30, gyroX * 5));
            const tiltY = Math.max(-30, Math.min(30, gyroY * 5));
            
            tugboat.style.transform = `perspective(500px) rotateX(${tiltY}deg) rotateY(${-tiltX}deg)`;
        }

        // atts
        function updateAccelerationDisplay() {
            const accel = sensorData.imu.accel;
            if (accel.x !== null && accel.y !== null && accel.z !== null) {
                const magnitude = Math.sqrt(
                    accel.x * accel.x + 
                    accel.y * accel.y + 
                    accel.z * accel.z
                ).toFixed(2);
                
                document.getElementById("acceleration").textContent = `${magnitude} m/s²`;
            }
        }

        function updateMagnetometerDisplay() {
            const mag = sensorData.imu.mag.magnitude;
            document.getElementById("magnetometer").textContent = 
                mag !== null ? mag.toFixed(2) + " μT" : "--.-- μT";
        }

        function updateSonarDisplay() {
            const element = document.getElementById('sonarDistance');
            if (sensorData.sonar.objects.length > 0) {
                const closest = sensorData.sonar.objects.reduce((prev, curr) => 
                    (prev.distance < curr.distance) ? prev : curr, {distance: Infinity});
                
                element.textContent = closest.distance.toFixed(2) + ' m';
                
                if (closest.distance < 2) {
                    element.classList.add('highlight');
                } else {
                    element.classList.remove('highlight');
                }
            } else {
                element.textContent = '--.-- m';
                element.classList.remove('highlight');
            }
        }

        function updateRadarDisplay() {
            const element = document.getElementById('radarSpeed');
            if (sensorData.radar.objects.length > 0) {
                const fastest = sensorData.radar.objects.reduce((prev, curr) => 
                    (prev.speed > curr.speed) ? prev : curr, {speed: 0});
                
                element.textContent = fastest.speed.toFixed(2) + ' m/s';
                
                if (fastest.speed > 3) {
                    element.classList.add('highlight');
                } else {
                    element.classList.remove('highlight');
                }
            } else {
                element.textContent = '--.-- m/s';
                element.classList.remove('highlight');
            }
        }

        function updateLidarDisplay() {
            const element = document.getElementById('lidarDistance');
            if (sensorData.lidar.objects.length > 0) {
                const closest = sensorData.lidar.objects.reduce((prev, curr) => 
                    (prev.distance < curr.distance) ? prev : curr, {distance: Infinity});
                
                element.textContent = closest.distance.toFixed(2) + ' m';
            } else {
                element.textContent = '--.-- m';
            }
        }

        function updateGpsDisplay() {
    document.getElementById('gpsLat').textContent = 
        sensorData.gps.latitude !== null ? sensorData.gps.latitude.toFixed(6) + '°' : '--.------°';
    document.getElementById('gpsLon').textContent = 
        sensorData.gps.longitude !== null ? sensorData.gps.longitude.toFixed(6) + '°' : '--.------°';
    
    const speedElement = document.getElementById('gpsSpeed');
    const speedValue = sensorData.gps.speed !== null ? sensorData.gps.speed.toFixed(1) : '--.-';
    speedElement.innerHTML = speedValue + ' <span class="unit">m/s</span>';
    
    const accelElement = document.getElementById('acceleration');
    const accel = sensorData.imu.accel;
    if (accel.x !== null && accel.y !== null && accel.z !== null) {
        const magnitude = Math.sqrt(accel.x**2 + accel.y**2 + accel.z**2).toFixed(2);
        accelElement.innerHTML = magnitude + ' <span class="unit">m/s²</span>';
    } else {
        accelElement.innerHTML = '--.-- <span class="unit">m/s²</span>';
    }
    
    if (sensorData.gps.speed > 2 && sensorData.gps.speed !== null) {
        speedElement.classList.add('highlight');
    } else {
        speedElement.classList.remove('highlight');
            }
        }

        function updateMotorDisplay() {
            const element = document.getElementById('motorRpm');
            element.textContent = 
                sensorData.motor.rpm !== null ? sensorData.motor.rpm : '----';
            
            if (sensorData.motor.rpm !== null && sensorData.motor.rpm > 3000) {
                element.classList.add('highlight');
            } else {
                element.classList.remove('highlight');
            }
        }

        function updateHeliceDisplay() {
            document.getElementById('heliceLeft').textContent = 
                sensorData.helice.left !== null ? sensorData.helice.left + ' rpm' : '---- rpm';
            document.getElementById('heliceRight').textContent = 
                sensorData.helice.right !== null ? sensorData.helice.right + ' rpm' : '---- rpm';
        }

        function updateMotorTempDisplay() {
            const element = document.getElementById('tempMotor');
            element.textContent = 
                sensorData.motor.temp !== null ? sensorData.motor.temp.toFixed(1) + ' °C' : '--.- °C';
            
            if (sensorData.motor.temp > 90) {
                element.innerHTML = '<span class="status-indicator status-danger"></span>' + element.textContent;
                element.classList.add('highlight');
            } else if (sensorData.motor.temp > 70) {
                element.innerHTML = '<span class="status-indicator status-warning"></span>' + element.textContent;
                element.classList.remove('highlight');
            } else if (sensorData.motor.temp !== null) {
                element.innerHTML = '<span class="status-indicator status-good"></span>' + element.textContent;
                element.classList.remove('highlight');
            } else {
                element.innerHTML = element.textContent;
            }
        }

        function updateEletricaDisplay() {
            document.getElementById('tempEletrica').textContent = 
                sensorData.eletrica.temp !== null ? sensorData.eletrica.temp.toFixed(1) + ' °C' : '--.- °C';
            document.getElementById('umidadeEletrica').textContent = 
                sensorData.eletrica.umid !== null ? sensorData.eletrica.umid.toFixed(1) + ' %' : '--.- %';
        }

        function updateBateriaDisplay() {
            const voltsElement = document.getElementById('batVolts');
            const ampsElement = document.getElementById('batAmps');
            
            voltsElement.textContent = 
                sensorData.eletrica.volts !== null ? sensorData.eletrica.volts.toFixed(1) + ' V' : '--.- V';
            ampsElement.textContent = 
                sensorData.eletrica.amps !== null ? sensorData.eletrica.amps.toFixed(1) + ' A' : '--.- A';
            
            if (sensorData.eletrica.volts !== null && sensorData.eletrica.volts < 11) {
                voltsElement.classList.add('highlight');
            } else {
                voltsElement.classList.remove('highlight');
            }
        }

        function updateMotorPowerDisplay() {
            document.getElementById('motorVolts').textContent = 
                sensorData.motor.volts !== null ? sensorData.motor.volts.toFixed(1) + ' V' : '--.- V';
            document.getElementById('motorAmps').textContent = 
                sensorData.motor.amps !== null ? sensorData.motor.amps.toFixed(1) + ' A' : '--.- A';
        }

        function clearObjectLabels() {
            objectLabels.forEach(label => {
                if (label.parentNode) {
                    label.parentNode.removeChild(label);
                }
            });
            objectLabels = [];
        }

        // objeto radar
        function createObjectLabel(text, x, y) {
            const label = document.createElement('div');
            label.className = 'object-label';
            label.textContent = text;
            
            label.style.left = `${x + 10}px`;
            label.style.top = `${y - 10}px`;
            
            document.body.appendChild(label);
            objectLabels.push(label);
            return label;
        }

        // radar animation
        function drawRadar(timestamp) {
            if (!lastRenderTime || timestamp - lastRenderTime >= 1000/targetFPS) {
                ctx.clearRect(0, 0, radar.width, radar.height);
                
                const centerX = radar.width / 2;
                const centerY = radar.height;
                const scale = radar.height / config.maxDistance;

                drawGrid(centerX, centerY, scale);
                drawSensorAreas(centerX, centerY, scale);
                animateSweep(centerX, centerY, scale);
                
                lastRenderTime = timestamp;
            }
            requestAnimationFrame(drawRadar);
        }

        function drawGrid(cx, cy, scale) {
            ctx.strokeStyle = "#006400";
            ctx.lineWidth = 1;
            ctx.setLineDash([5, 3]);
            
            for (let dist = 1; dist <= config.maxDistance; dist++) {
                const radius = dist * scale;
                ctx.beginPath();
                ctx.arc(cx, cy, radius, Math.PI, 0, false);
                ctx.stroke();
                
                if (dist % 3 === 0) {
                    ctx.fillStyle = "#00FF00";
                    ctx.font = "12px Arial";
                    ctx.fillText(`${dist}m`, cx + radius + 5, cy - 5);
                }
            }
            
            ctx.setLineDash([]);
            for (let ang = 0; ang <= 180; ang += 30) {
                const rad = (ang * Math.PI) / 180;
                ctx.beginPath();
                ctx.moveTo(cx, cy);
                ctx.lineTo(cx + radar.height * Math.cos(rad - Math.PI), 
                          cy + radar.height * Math.sin(rad - Math.PI));
                ctx.stroke();
                
                if (ang > 0 && ang < 180) {
                    const textX = cx + (radar.height - 20) * Math.cos(rad - Math.PI);
                    const textY = cy + (radar.height - 20) * Math.sin(rad - Math.PI);
                    ctx.fillText(`${ang}°`, textX, textY);
                }
            }
        }

        function drawSensorAreas(cx, cy, scale) {
            const radarGradient = ctx.createLinearGradient(cx, cy, cx, cy - (config.radar.range * scale));
            radarGradient.addColorStop(0, "rgba(255, 255, 0, 0.1)");
            radarGradient.addColorStop(1, "rgba(255, 255, 0, 0.3)");
            
            ctx.fillStyle = radarGradient;
            ctx.beginPath();
            ctx.moveTo(cx - (config.radar.width/2 * scale), cy);
            ctx.lineTo(cx - (config.radar.width/2 * scale), cy - (config.radar.range * scale));
            ctx.lineTo(cx + (config.radar.width/2 * scale), cy - (config.radar.range * scale));
            ctx.lineTo(cx + (config.radar.width/2 * scale), cy);
            ctx.closePath();
            ctx.fill();
            
            const lidarGradient = ctx.createLinearGradient(cx, cy, cx, cy - (config.lidar.range * scale));
            lidarGradient.addColorStop(0, "rgba(0, 255, 255, 0.1)");
            lidarGradient.addColorStop(1, "rgba(0, 255, 255, 0.3)");
            
            ctx.fillStyle = lidarGradient;
            ctx.beginPath();
            ctx.moveTo(cx - (config.lidar.width/2 * scale), cy);
            ctx.lineTo(cx - (config.lidar.width/2 * scale), cy - (config.lidar.range * scale));
            ctx.lineTo(cx + (config.lidar.width/2 * scale), cy - (config.lidar.range * scale));
            ctx.lineTo(cx + (config.lidar.width/2 * scale), cy);
            ctx.closePath();
            ctx.fill();
        }

        function animateSweep(cx, cy, scale) {
            sweepAngle += sweepDirection * sweepSpeed;
            if (sweepAngle >= 180 || sweepAngle <= 0) {
                sweepDirection *= -1;
            }
            
            const rad = (sweepAngle * Math.PI) / 180;
            
            const sweepGradient = ctx.createLinearGradient(cx, cy, 
                cx + (config.sonar.range * scale) * Math.cos(rad - Math.PI), 
                cy + (config.sonar.range * scale) * Math.sin(rad - Math.PI));
            sweepGradient.addColorStop(0, "rgba(0, 255, 0, 0.8)");
            sweepGradient.addColorStop(1, "rgba(0, 255, 0, 0.2)");
            
            ctx.beginPath();
            ctx.moveTo(cx, cy);
            ctx.lineTo(cx + (config.sonar.range * scale) * Math.cos(rad - Math.PI), 
                      cy + (config.sonar.range * scale) * Math.sin(rad - Math.PI));
            ctx.strokeStyle = sweepGradient;
            ctx.lineWidth = 2;
            ctx.shadowBlur = 10;
            ctx.shadowColor = "#00FF00";
            ctx.stroke();
            ctx.shadowBlur = 0;
            
            document.getElementById("sweepAngle").textContent = Math.floor(sweepAngle) + '°';
            
            clearObjectLabels();
            
            // renderização sonar
            sensorData.sonar.objects.forEach(obj => {
                if (obj.distance !== null && obj.angle !== null) {
                    const objectAngle = obj.angle * Math.PI / 180;
                    const objectDist = obj.distance * scale;
                    
                    const objectX = cx + objectDist * Math.cos(objectAngle - Math.PI);
                    const objectY = cy + objectDist * Math.sin(objectAngle - Math.PI);
                    
                    ctx.beginPath();
                    ctx.arc(objectX, objectY, 5, 0, Math.PI * 2);
                    ctx.fillStyle = "#FF0000";
                    ctx.shadowBlur = 15;
                    ctx.shadowColor = "#FF0000";
                    ctx.fill();
                    ctx.shadowBlur = 0;
                    
                    ctx.beginPath();
                    ctx.moveTo(cx, cy);
                    ctx.lineTo(objectX, objectY);
                    ctx.strokeStyle = "rgba(255, 0, 0, 0.3)";
                    ctx.lineWidth = 1;
                    ctx.stroke();
                    
                    const labelText = `${obj.distance.toFixed(1)}m\n${obj.speed.toFixed(1)}m/s\n${obj.direction.toFixed(0)}°`;
                    createObjectLabel(labelText, objectX + radar.offsetLeft, objectY + radar.offsetTop);
                }
            });

            // renderização radar
            sensorData.radar.objects.forEach(obj => {
                if (obj.speed !== null && obj.angle !== null) {
                    const objectAngle = obj.angle * Math.PI / 180;
                    const objectDist = Math.min(obj.distance * scale, config.radar.range * scale);
                    
                    const objectX = cx + objectDist * Math.cos(objectAngle - Math.PI);
                    const objectY = cy + objectDist * Math.sin(objectAngle - Math.PI);
                    
                    ctx.beginPath();
                    ctx.arc(objectX, objectY, 4, 0, Math.PI * 2);
                    ctx.fillStyle = "#FFFF00";
                    ctx.shadowBlur = 10;
                    ctx.shadowColor = "#FFFF00";
                    ctx.fill();
                    ctx.shadowBlur = 0;
                    
                    const labelText = `${obj.speed.toFixed(1)}m/s\n${obj.distance.toFixed(1)}m\n${obj.direction.toFixed(0)}°`;
                    createObjectLabel(labelText, objectX + radar.offsetLeft, objectY + radar.offsetTop);
                }
            });
            
            // renderizar sonar
            sensorData.lidar.objects.forEach(obj => {
                if (obj.distance !== null && obj.angle !== null) {
                    const objectAngle = obj.angle * Math.PI / 180;
                    const objectDist = obj.distance * scale;
                    
                    const objectX = cx + objectDist * Math.cos(objectAngle - Math.PI);
                    const objectY = cy + objectDist * Math.sin(objectAngle - Math.PI);
                    
                    ctx.beginPath();
                    ctx.arc(objectX, objectY, 3, 0, Math.PI * 2);
                    ctx.fillStyle = "#00FFFF";
                    ctx.shadowBlur = 8;
                    ctx.shadowColor = "#00FFFF";
                    ctx.fill();
                    ctx.shadowBlur = 0;
                    
                    const labelText = `${obj.distance.toFixed(1)}m\n${obj.speed.toFixed(1)}m/s`;
                    createObjectLabel(labelText, objectX + radar.offsetLeft, objectY + radar.offsetTop);
                }
            });
        }

        // start
        initCanvas();
        drawRadar();
    </script>
</body>
</html>