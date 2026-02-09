const backendUrl = process.env.REACT_APP_BACKEND_URL;

export const fetchStatus = async () => {
    console.log('fetching status');
    const response = await fetch(backendUrl + '/get_status');
    return await response.json();
}

export const fetchAllData = async (lastTimestamp) => {
    console.log('fetching all data with timestamp: ' + lastTimestamp);
    const response = await fetch(backendUrl + '/get_all_data' + '?lastTimestamp=' + lastTimestamp);
    return await response.json();
}

export const fetchAllTempData = async (lastTimestamp) => {
    console.log('fetching all temp data with timestamp: ' + lastTimestamp);
    const response = await fetch(backendUrl + '/get_temp_data' + '?lastTimestamp=' + lastTimestamp);
    return await response.json();
}

export const fetchUplinkData = async () => {
    const response = await fetch(backendUrl + '/get_uplink_data');
    return await response.json();
}
export const postToRocket = async (description, value) => {
    console.log('starting motor');
    const response = await fetch(backendUrl + '/post-to-rocket' + '?description=' + description + '&value=' + value, {
        method: 'POST',
    });
    return await response.json();
}

export const clearUplinkData = async () => {
    const response = await fetch(backendUrl + '/clear_uplink_data', {
        method: 'POST',
    });
    return response.json();
};

export const getIRImmage = async (lastTimestamp) => {
    const response = await fetch(backendUrl + '/get_IR_image' + '?lastTimestamp=' + lastTimestamp);
    return await response.json();
}