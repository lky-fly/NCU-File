function [PATH_C] = check_PATH(PATH_T,diri_in,dirf_in)
%检测find_tangent_lines函数所找到的路径，是否存在符合前后所连接圆弧旋转方向匹配的组合

if(~isempty(PATH_T))  
    PATH_correct=-1;
     %确保有与diri相符的，从初始圆轨迹出来的路径
     for k=1:4
         if(PATH_T(k,6)==diri_in)
             PATH_correct=1;
         else
             PATH_T(k,1:8)=[0 0 0 0 0 0 0 -1];
         end
     end 
     if(PATH_correct>0)
          %确保上一个轨迹的dirf与下一个轨迹的diri相同
          for k=0:length(PATH_T(1,:))/8-2
              dirf_last=0;%记录上一个轨迹的dirf
              dirf_num=0;%记录上一个轨迹的dirf的数目
              for n=1:4
                  if(PATH_T(n,8*k+7)~=dirf_last&&PATH_T(n,8*k+8)>0)
                      dirf_last=PATH_T(n,8*k+7);
                      dirf_num=dirf_num+1;
                  end
              end
              path_correct=-1;
              if(dirf_num==1)
                  for n=1:4
                      if(PATH_T(n,8*(k+1)+6)==dirf_last)
                          path_correct=1;
                      else
                          PATH_T(n,8*(k+1)+1:8*(k+2))=[0 0 0 0 0 0 0 -1];
                      end
                  end
              else if(dirf_num>=2)path_correct=1;
                  end
              if(path_correct<0)
                  PATH_correct=-1;
                  break;
              end
              end
          end
     end
     
     if(PATH_correct>0)
          PATH_correct=-1;
          %确保有与dirf相符的，回到终止圆轨迹的路径
          for k=1:4
             if (PATH_T(k,length(PATH_T(1,:))-1)==dirf_in)
                 PATH_correct=1;
             else
                 PATH_T(k,(length(PATH_T(1,:))-7):(length(PATH_T(1,:))))=[0 0 0 0 0 0 0 -1];
             end
          end 
          if(PATH_correct>0)
          %确保后一个轨迹的diri与前一个轨迹的dirf相同
              for k=length(PATH_T(1,:))/8:-1:2
                  diri_last=0;%记录后一个轨迹的diri
                  diri_num=0;%记录后一个轨迹的diri的数目
                  for n=1:4
                      if(PATH_T(n,8*k-2)~=diri_last&&PATH_T(n,8*k)>0)
                          diri_last=PATH_T(n,8*k-2);
                          diri_num=diri_num+1;
                      end
                  end
                  path_correct=-1;
                  if(diri_num==1)
                      for n=1:4
                          if(PATH_T(n,8*(k-1)-1)==diri_last)
                              path_correct=1;
                          else
                              PATH_T(n,8*(k-2)+1:8*(k-1))=[0 0 0 0 0 0 0 -1];
                          end
                      end
                  else if(diri_num>=2)path_correct=1;
                      end
                  if(path_correct<0)
                      PATH_correct=-1;
                      break;
                  end
                  end
              end                  
          end
     end

      if(PATH_correct<0)
           %PATH_T中没有符合旋转方向匹配的可能组合
            PATH_C=[];
      else
          PATH_C=PATH_T;
      end
else
    PATH_C=[];
end
end

