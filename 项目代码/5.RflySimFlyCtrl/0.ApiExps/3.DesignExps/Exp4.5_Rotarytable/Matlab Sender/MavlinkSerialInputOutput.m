function MavlinkSerialInputOutput(block)
% Level-2 MATLAB file S-Function for inherited sample time demo.
%   Copyright 1990-2009 The MathWorks, Inc.

  setup(block);
  
%endfunction

function setup(block)
%   %% Register a single dialog parameter
  block.NumDialogPrms  = 3;
  %% Register number of input and output ports
  block.NumInputPorts  = 2;
  block.NumOutputPorts = 2;

  %% Setup functional port properties to dynamically
  %% inherited.
  block.SetPreCompOutPortInfoToDynamic;
  block.SetPreCompInpPortInfoToDynamic;
  
  block.OutputPort(1).Dimensions= 2048;  
  block.OutputPort(1).DatatypeID   = 3; % uint8
  block.OutputPort(1).Complexity   = 'Real';
  block.OutputPort(1).SamplingMode = 'Sample';
  
  block.OutputPort(2).Dimensions       = 1;
  block.OutputPort(2).DatatypeID   = 5; % uint16
  block.OutputPort(2).Complexity   = 'Real';
  block.OutputPort(2).SamplingMode = 'Sample'; 
  
  block.InputPort(1).Dimensions       = 300;
  block.InputPort(1).DatatypeID   = 3; % uint8
  block.InputPort(1).Complexity   = 'Real';
  block.InputPort(1).SamplingMode = 'Sample';
  
  block.InputPort(2).Dimensions       = 1;
  block.InputPort(2).DatatypeID   = 5; % uint16
  block.InputPort(2).Complexity   = 'Real';
  block.InputPort(2).SamplingMode = 'Sample'; 
  
  
  %% Set block sample time to inherited
  timeSample = -1;
  if block.DialogPrm(3).Data >0
      timeSample = block.DialogPrm(3).Data;
  end
  block.SampleTimes = [timeSample 0];
  
  %% Set the block simStateCompliance to default (i.e., same as a built-in block)
  block.SimStateCompliance = 'DefaultSimState';

  %% Register methods 
  block.RegBlockMethod('Outputs',                 @Output);   
  block.RegBlockMethod('Start', @Start);
  block.RegBlockMethod('Terminate', @Terminate);
  block.RegBlockMethod('PostPropagationSetup', @DoPostPropSetup);  
%endfunction

  
%endfunction

function Output(block)
%'debug begin*******************************************************************'
    userData = get_param(block.BlockHandle, 'UserData');
    block.OutputPort(2).Data=uint16(0);
    block.OutputPort(1).Data(1)=uint8(0);
    if isfield(userData, 'zzzSimulinkSerialObject')
        serialObj = userData.zzzSimulinkSerialObject;
        data = uint8(0);
        lenData = 0;
        len = serialObj.BytesAvailable;
        while len >0
            data(lenData+1:lenData+len) = fread(serialObj, len, 'uint8');
            lenData = lenData+len;
            len = serialObj.BytesAvailable;
        end
        
        if lenData>2048
            lenData=2048;
        end
        
        if lenData>8 
            block.OutputPort(1).Data(1:lenData)=data(1:lenData);
            block.OutputPort(2).Data=uint16(lenData);             
        end
        
        
        %while ~strcmp(get(serialObj,'TransferStatus'),'idle')
        %    % Just wait until previous async fwrite is complete.
        %    pause(0.01);
        %end
        
        %向PIX发送部分
        inputDataLen=block.InputPort(2).Data;
        %判断数据是否有效
        if inputDataLen>0 && inputDataLen<=300
            lenindex = uint16(block.Dwork(2).data(1));
            %将数据存入缓存区
            if lenindex+inputDataLen<=2048
                block.Dwork(1).data(lenindex+1:lenindex+inputDataLen) = block.InputPort(1).Data(1:inputDataLen);
                block.Dwork(2).data(1)=lenindex+inputDataLen;
            end         
        end
        
        if strcmp(get(serialObj,'TransferStatus'),'idle')
            if block.Dwork(2).data(1)>0
                writeData=block.Dwork(1).data(1: block.Dwork(2).data(1));
                fwrite(serialObj, writeData, 'uint8', 'async');
                block.Dwork(2).data(1) = 0;               
            end
        end
        
        
    end
  %block.OutputPort(1).Data = block.Dwork(1).Data;
  
%endfunction

function DoPostPropSetup(block)
  
  %== Restore output value during timeout to Dwork space ==
  %接收用
  block.NumDworks = 2;
  block.Dwork(1).Name            = 'SendDataBuffer';
  block.Dwork(1).Dimensions      = 2048;
  block.Dwork(1).DatatypeID      = 3;
  block.Dwork(1).Complexity      = 'Real'; % real
  
  block.Dwork(2).Name            = 'SendDataLen';
  block.Dwork(2).Dimensions      = 1;
  block.Dwork(2).DatatypeID      = 5;
  block.Dwork(2).Complexity      = 'Real'; % real
  
  

function Start(block)
    % Get the user data and set it to serial object.
    userData = get(block.BlockHandle, 'UserData');
    
    block.Dwork(2).data = uint16(0);
    
    if ~isfield(userData, 'zzzSimulinkSerialObject')
        % Create the serial object. 
        serialObj = serial(block.DialogPrm(1).Data);
        %serialObj = eval(block.DialogPrm(1).Data);
        % Set the required parameters from the block mask. 
        set(serialObj, 'BaudRate', block.DialogPrm(2).Data, ...
                       'DataBits', 8, ...
                       'Parity',   'none', ...
                       'StopBits', 1, ...
                       'FlowControl', 'none');
        set(serialObj, 'InputBufferSize',2048);
        set(serialObj, 'OutputBufferSize',2048);
        
         userData.zzzSimulinkSerialObject = serialObj;
         % Set the number of blocks using the object 
         userData.zzzReferenceSendInstance = 0;
         userData.zzzReferenceReceiveInstance = 0;
         % Set the User data field with the serial object. 
         set_param(block.BlockHandle, 'UserData', userData);
    else
        serialObj = userData.zzzSimulinkSerialObject;
    end
     
     % Open the Serial object. 
     isClosed = strcmpi(get(serialObj, 'Status'), 'closed');
     if isClosed
        fopen(serialObj);
     end
     
%endfunction Start



function Terminate(block)
    % Call the terminate method for serial objects. 
    
    % Get the serial object. 
    userData = get_param(block.BlockHandle, 'UserData');
    
    if isfield(userData, 'zzzSimulinkSerialObject')
        serialObj = userData.zzzSimulinkSerialObject;

        % Check if the object is still valid. 
        if isa(serialObj, 'serial') && isvalid(serialObj)
            % Check if receive and transmit operations are done.
            while ~(strcmpi(get(serialObj, 'TransferStatus'), 'idle'))
                % Pause for some time for asynchronous operation to get over.
                pause(0.01);
            end

            % Close the underlying object.
            fclose(serialObj);

            % Delete the underlying object.
            delete(serialObj);
        end
    end
    
    % Clean up.
    userData = [];
    set_param(block.BlockHandle, 'UserData', userData);
%endfunction Terminate
