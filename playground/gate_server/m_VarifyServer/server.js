//定义grpc服务函数
async function GetVarifyCode(call, callback) {
    console.log("email is ", call.request.email)//已经处理好序列了，同时也找到了对应的服务，可以直接调用对象实例了
    try{
        uniqueId = uuidv4();
        console.log("uniqueId is ", uniqueId)
        let text_str =  '您的验证码为'+ uniqueId +'请三分钟内完成注册'
        //发送邮件
        let mailOptions = {
            from: 'secondtonone1@163.com',
            to: call.request.email,
            subject: '验证码',
            text: text_str,
        };

        let send_res = await emailModule.SendMail(mailOptions);
        console.log("send res is ", send_res)

        callback(null, { email:  call.request.email,
            error:const_module.Errors.Success
        }); 


    }catch(error){
        console.log("catch error is ", error)

        callback(null, { email:  call.request.email,
            error:const_module.Errors.Exception
        }); //一个回调，通过回调传输消息或错误码
    }

}

function main() {
    var server = new grpc.Server()
    server.addService(message_proto.VarifyService.service, { GetVarifyCode: GetVarifyCode })//定义了服务和映射对象
    server.bindAsync('0.0.0.0:50051', grpc.ServerCredentials.createInsecure(), () => {  //绑定端口和启动
        server.start()
        console.log('grpc server started')        
    })
}

main()