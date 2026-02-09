import React, {useEffect, useState} from 'react';
import './dashboard.css';
import {fetchAllData, fetchAllTempData} from './controller';
import TemperatureOfUVLEDsChart from "./charts/temperatureOfUVLEDsChart";
import AmbientPressureChart from "./charts/ambientPressureChart";
import AmbientAccelerationChart from "./charts/ambientAccelerationChart";
import DistanceChart from "./charts/distanceChart";
import ExtrudateTemperatureChart from "./charts/extrudateTemperatureChart";
import ResinTemperatureChart from "./charts/resinTemperatureChart";
import CameraStatus from "./charts/cameraWorking";

import {
    Chart as ChartJS,
    CategoryScale,
    LinearScale,
    PointElement,
    LineElement,
    Title,
    Tooltip,
    Legend
} from 'chart.js';

ChartJS.register(
    CategoryScale,
    LinearScale,
    PointElement,
    LineElement,
    Title,
    Tooltip,
    Legend
);


const Dashboard = () => {
    const [timestamps, setTimestamps] = useState([]);
    const [tempTimestamps, setTempTimestamps] = useState([]);
    const [ambientPressure, setAmbientPressure] = useState([]);
    const [accelerationX, setAccelerationX] = useState([]);
    const [accelerationY, setAccelerationY] = useState([]);
    const [accelerationZ, setAccelerationZ] = useState([]);
    const [distance, setDistance] = useState([]);
    const [extrudateTemperature1, setExtrudateTemperature1] = useState([]);
    const [extrudateTemperature2, setExtrudateTemperature2] = useState([]);
    const [resinTemperature1, setResinTemperature1] = useState([]);
    const [resinTemperature2, setResinTemperature2] = useState([]);
    const [temperatureOfUVLEDs1, setTemperatureOfUVLEDs1] = useState([]);
    const [temperatureOfUVLEDs2, setTemperatureOfUVLEDs2] = useState([]);
    const [iRCamGoodImage, setIRCamGoodImage] = useState([]);
    const maxAmountDataPoints = 100;

    useEffect(() => {
        const interval = setInterval(() => {
            getAllData(timestamps.length > 0 ? timestamps[timestamps.length - 1] : 0);
            getAllTimeData(tempTimestamps.length > 0 ? tempTimestamps[tempTimestamps.length - 1] : 0);
        }, 500);

        return () => clearInterval(interval);
    }, [timestamps, tempTimestamps, ambientPressure, accelerationX, accelerationY, accelerationZ, distance,
        resinTemperature1, resinTemperature2, extrudateTemperature1, extrudateTemperature2, temperatureOfUVLEDs1, temperatureOfUVLEDs2, iRCamGoodImage]);

    const getAllData = async (currentTimestamp) => {
        const allData = await fetchAllData(currentTimestamp);
        setTimestamps((prevData) => updateState(prevData, allData.time));
        setAmbientPressure((prevData) => updateState(prevData, allData.AmbientPressure));
        setAccelerationX((prevData) => updateState(prevData, allData.AmbientAccelerationX));
        setAccelerationY((prevData) => updateState(prevData, allData.AmbientAccelerationY));
        setAccelerationZ((prevData) => updateState(prevData, allData.AmbientAccelerationZ));
        setDistance((prevData) => updateState(prevData, allData.DistanceBetweenNozzleAndPrintingBed));
    };

    const getAllTimeData = async (currentTimestamp) => {
        const allTempData = await fetchAllTempData(currentTimestamp);
        setTempTimestamps((prevData) => updateState(prevData, allTempData.time));
        setExtrudateTemperature1((prevData) => updateState(prevData, allTempData.TemperatureOfExtrudate1));
        setExtrudateTemperature2((prevData) => updateState(prevData, allTempData.TemperatureOfExtrudate2));
        setResinTemperature1((prevData) => updateState(prevData, allTempData.TemperatureOfResinCartriges1));
        setResinTemperature2((prevData) => updateState(prevData, allTempData.TemperatureOfResinCartriges2));
        setTemperatureOfUVLEDs1((prevData) => updateState(prevData, allTempData.TemperatureOfUVLEDs1));
        setTemperatureOfUVLEDs2((prevData) => updateState(prevData, allTempData.TemperatureOfUVLEDs2));
        setIRCamGoodImage((prevData) => updateState(prevData, allTempData.IrCamWorking));
    }

    const updateState = (prevData, newData) => {
        const combinedData = [...prevData, ...newData];
        if (combinedData.length > maxAmountDataPoints) {
            combinedData.splice(0, combinedData.length - maxAmountDataPoints);
        }
        return combinedData;
    };


    return (
        <div className="dashboard-container">
            <h1>Dashboard</h1>
            <div className="chart-container">
                <AmbientPressureChart pressureData={ambientPressure} timestamps={timestamps}/>
            </div>
            <div className="chart-container">
                <AmbientAccelerationChart accelerationDataX={accelerationX} accelerationDataY={accelerationY}
                                          accelerationDataZ={accelerationZ} timestamps={timestamps}/>
            </div>
            <div className="chart-container">
                <DistanceChart distanceData={distance} timestamps={timestamps}/>
            </div>
            <div className="chart-container">
                <ResinTemperatureChart temperatureData1={extrudateTemperature1} temperatureData2={extrudateTemperature2}
                                       timestamps={tempTimestamps}/>
            </div>
            <div className="chart-container">
                <ExtrudateTemperatureChart temperatureData1={temperatureOfUVLEDs1}
                                           temperatureData2={resinTemperature1}
                                           timestamps={tempTimestamps}/>
            </div>
            <div className="chart-container">
                <TemperatureOfUVLEDsChart temperatureData1={temperatureOfUVLEDs2}
                                          temperatureData2={resinTemperature2}
                                          timestamps={tempTimestamps}/>
            </div>
            <div className="chart-container">
                <CameraStatus cameraData={iRCamGoodImage} timestamps={timestamps}/>
            </div>
        </div>);
}

export default Dashboard;