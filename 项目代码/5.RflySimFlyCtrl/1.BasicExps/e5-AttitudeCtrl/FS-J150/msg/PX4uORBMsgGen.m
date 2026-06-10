isFirmwareLessThan1_8=false;
PX4Path='C:\PX4PSP';
PSPPath=fullfile(codertarget.pixhawk.internal.getSpPkgRootDir,'+codertarget','+pixhawk','+CMAKE_Utils');
if exist([PSPPath,'\CmakeInfo.mat'],'file')
    load([PSPPath,'\CmakeInfo.mat']);
    load([PSPPath,'\FirmwareVersion.mat']);
    if exist('Px4PSP_CmakeInfo','var')
        Px4_Base_Dir=Px4PSP_CmakeInfo.Px4_Base_Dir;
        disp('Found PX4PSP Path.')
    end
    if exist('FirmwareVersion','var')
        if str2num(FirmwareVersion)<2.5 % the Firmware verison <= 1.8 
            isFirmwareLessThan1_8=true;
        end
        disp('Found PX4 Firmware version.')
    end
end

addLoggerList=[];

fullpath = mfilename('fullpath');
[path,name]=fileparts(fullpath);
AFileList = dir([path,'\*.msg']);
for ii=1:length(AFileList)
    nuttx_str = [AFileList(ii).folder,'\',AFileList(ii).name];
    fid = fopen(nuttx_str);
    strTmp=[];
    while ~feof(fid)         
         str = string(fgetl(fid));
         if isFirmwareLessThan1_8 && contains(str,'uint64 timestamp')
             continue;
         end      
         strTmp=[strTmp;str];
    end
    fclose(fid);

    fiName = AFileList(ii).name(1:end-4);
    fiNameUp = fiName;
    fiNameLow = fiName;
    
    if contains(fiName,'_')
        msg_list = strsplit(fiName,'_');
        UpStr='';
        for i=1:length(msg_list)
            crStr=msg_list{1,i};
            crStr=[upper(crStr(1)),crStr(2:end)];
            UpStr=[UpStr,crStr];
        end
        fiNameUp=UpStr;
    else
        MsgFileName = regexprep(fiName,'(.)([A-Z][a-z]+)','$1_$2');
        MsgFileName = regexprep(MsgFileName,'([a-z0-9])([A-Z])','$1_$2');
        fiNameLow=lower(MsgFileName);
    end
    
    if str2num(FirmwareVersion)>7.5
        fiName=fiNameUp;
    else
        fiName=fiNameLow;
    end

    nuttx_str=[Px4_Base_Dir,'\Firmware\msg\',fiName,'.msg'];
    fid = fopen(nuttx_str,'w+');
    for i=1:length(strTmp)
        fprintf(fid, '%s\n', strTmp(i,:));
    end
    fclose(fid);
    
    fiName = [fiName,'.msg'];
    msgName=fiName;


    nuttx_str = [Px4_Base_Dir,'\Firmware\msg\CMakeLists.txt'];
    fid = fopen(nuttx_str);
    strTmp=[];
    isMsgExist=false;
    idx=50;
    i=1;
    while ~feof(fid)         
         str = string(fgetl(fid));
         if contains(str,fiName)
             isMsgExist=true;
             break;
         end
         if str2num(FirmwareVersion)>7.5
            if contains(str,'RcParameterMap.msg')
                idx=i;
            end
         else
            if contains(str,'actuator_controls.msg')
                idx=i;
            end            
         end

         strTmp=[strTmp;str];
         i=i+1;
    end
    fclose(fid);    
    
    if ~isMsgExist
        strTmp=[strTmp(1:idx);"	"+string(fiName);strTmp(idx+1:end)];
        fid = fopen(nuttx_str,'w+');
        for i=1:length(strTmp)
            fprintf(fid, '%s\n', strTmp(i,:));
        end
        fclose(fid);
    end
    addLoggerList=[addLoggerList;string(fiNameLow)];
end


LogName='logger.cpp';
if str2double(FirmwareVersion)>4.5
    LogName='logged_topics.cpp';
end
nuttx_str = [Px4_Base_Dir,'\Firmware\src\modules\logger\',LogName];

for i=1:length(addLoggerList)
    logMsgName=['add_topic("',char(addLoggerList(i)),'", 20);'];
    
    fid = fopen(nuttx_str);
    strTmp=[];
    j=0;
    add_default_topics_idx=0;
    msg_idx=0;
    while ~feof(fid)
        j=j+1;
        str = string(fgetl(fid));
        if add_default_topics_idx<1 && contains(str,'::add_default_topics()')
            add_default_topics_idx=j;
        end
        
        if msg_idx<1 && contains(str,logMsgName)
            msg_idx=j;
        end                
        
        strTmp=[strTmp;str];
    end
    fclose(fid);
    

    if msg_idx<1 && add_default_topics_idx>1

        strTmp = [strTmp(1:add_default_topics_idx+1);"	"+logMsgName;strTmp(add_default_topics_idx+2:end)];
        fid = fopen(nuttx_str,'w+');
        for k=1:length(strTmp)
            fprintf(fid, '%s\n', strTmp(k,:));
        end
        fclose(fid);              
    end    
end
        

disp('PX4 Firmware uORB modified.')