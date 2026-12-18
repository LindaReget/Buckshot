import { DurableObject } from "cloudflare:workers";

const bullT = [ 500, 1000 ];
const blockT = [120, 120, 200, 120, 50];
const unblockT = [120, 120, 200, 200, 50];
const fireT = [250, 450, 300, 200, 75];
const prereloadT = [1000, 3000, 1250, 1000, 250];
const reloadT = [500, 500, 750, 1750, 1000];
const chuckT = [500, 0, 750, 0, 0];

export class Main extends DurableObject {
	constructor(ctx, env){
		super(ctx, env);
		ctx.storage.sql.exec(`
			CREATE TABLE IF NOT EXISTS ENTITYS (
				id TEXT PRIMARY KEY,
				date TEXT NOT NULL,
				body TEXT NOT NULL CHECK (json_valid(body))
			)
		`)
		ctx.storage.sql.exec(`
			CREATE TABLE IF NOT EXISTS OBJECTS (
				id TEXT PRIMARY KEY,
				body TEXT NOT NULL CHECK (json_valid(body))
			)
		`)
		ctx.storage.sql.exec(`
			CREATE TABLE IF NOT EXISTS STATE (
				prop TEXT PRIMARY KEY,
				body TEXT NOT NULL CHECK (json_valid(body)),
				value INTEGER
			)
		`)
	}
	async fetch(request){
		const id = crypto.randomUUID();
		console.log(id + " joined");
		
		const entobj = this.ctx.storage.sql.exec(`SELECT body FROM ENTITYS`).toArray();
		let tcount = 0;
		let fcount = 0;
		for(let i = 0; i < entobj.length; ++i){
			if(JSON.parse(entobj[i].body).team){ ++tcount; }
			else{ ++fcount; }
		}
		this.ctx.storage.sql.exec(
			`INSERT INTO ENTITYS ( id, date, body ) VALUES ( ?, ?, ? )`,
			id, new Date().toISOString(),
			JSON.stringify({
				type: 0,
				mhealth: 150,
				health: 150,
				team: fcount > tcount,
				ammo: 5,
				mammo: 5,
				chucked: true,
				state: 0,
				lstate: Date.now()
			})
		);

		const pair = new WebSocketPair();
		const [cli, sev] = Object.values(pair);
		this.ctx.acceptWebSocket(sev);
	
		sev.serializeAttachment({id: id});
		
		for(const wss of this.ctx.getWebSockets().filter(wss => wss.readyState === WebSocket.OPEN)){
			let meta = wss.deserializeAttachment();
			if(meta.id == id){ continue; }
			let str = this.INFO(meta);
			wss.send(str.length.toString(16).padStart(8, '0') + str);
		}
		
		return new Response(null, { status: 101, webSocket: cli });
	}
	async webSocketMessage(ws, message){
		this.OBJECTHandler();
		if(message[0] === "/"){
			if(message === "/INFO"){
				const meta = ws.deserializeAttachment();
				let str = this.INFO(meta);
				ws.send(str.length.toString(16).padStart(8, '0') + str);	
			}
			else if(message === "/UPDATE"){}
		}
		else{
			try{
				const data = JSON.parse(message);
				if(data?.act === "ACTION"){
					if(data.action === "BLOCK"){
						const meta = ws.deserializeAttachment();
						const str = this.BLOCK(meta);
						if(str === ""){ console.error("Error in block, empty response str"); }
						else if(str === "INFO"){
							const meta = ws.deserializeAttachment();
							let str = this.INFO(meta);
							ws.send(str.length.toString(16).padStart(8, '0') + str);
							console.error(meta.id, "was desynced");
						} else{
							for(const wss of this.ctx.getWebSockets().filter(wss => wss.readyState == WebSocket.OPEN)){
								wss.send(str.length.toString(16).padStart(8, '0') + str);
							}
							console.log(meta.id, "blocked");
						}
					} else if(data.action === "UNBLOCK"){
						const meta = ws.deserializeAttachment();
						const str = this.UNBLOCK(meta);
						if(str === ""){ console.error("Error in block, empty response str"); }
						else if(str === "INFO"){
							const meta = ws.deserializeAttachment();
							let str = this.INFO(meta);
							ws.send(str.length.toString(16).padStart(8, '0') + str);
							console.error(meta.id, "was desynced");
						} else{
							for(const wss of this.ctx.getWebSockets().filter(wss => wss.readyState == WebSocket.OPEN)){
								wss.send(str.length.toString(16).padStart(8, '0') + str);
							}
							console.log(meta.id, "unblocked");
						}
					} else if(data.action === "FIRE"){
						const meta = ws.deserializeAttachment();
						const str = this.FIRE(meta, data.target);
						if(str === ""){ console.error("Error in fire, empty response str"); }
						else if(str === "INFO"){
							const meta = ws.deserializeAttachment();
							let str = this.INFO(meta);
							ws.send(str.length.toString(16).padStart(8, '0') + str);
							console.error(meta.id, "was desynced");
						} else{
							for(const wss of this.ctx.getWebSockets().filter(wss => wss.readyState == WebSocket.OPEN)){
								wss.send(str.length.toString(16).padStart(8, '0') + str);
							}
							console.log(meta.id, "fired");
						}
					} else if(data.action === "PRERELOAD"){
						const meta = ws.deserializeAttachment();
						const str = this.PRERELOAD(meta);
						if(str === ""){ console.error("Error in reload, empty response str"); }
						else if(str === "INFO"){
							const meta = ws.deserializeAttachment();
							let str = this.INFO(meta);
							ws.send(str.length.toString(16).padStart(8, '0') + str);
							console.error(meta.id, "was desynced");
						} else{
							for(const wss of this.ctx.getWebSockets().filter(wss => wss.readyState == WebSocket.OPEN)){
								wss.send(str.length.toString(16).padStart(8, '0') + str);
							}
							console.log(meta.id, "prereloaded");
						}
					} else if(data.action === "RELOAD"){
						const meta = ws.deserializeAttachment();
						const str = this.RELOAD(meta);
						if(str === ""){ console.error("Error in reload, empty response str"); }
						else if(str == "OK"){ console.log(meta.id, "reloaded"); }
						else if(str === "INFO"){
							const meta = ws.deserializeAttachment();
							let str = this.INFO(meta);
							ws.send(str.length.toString(16).padStart(8, '0') + str);
							console.error(meta.id, "was desynced");
						} else{
							for(const wss of this.ctx.getWebSockets().filter(wss => wss.readyState == WebSocket.OPEN)){
								wss.send(str.length.toString(16).padStart(8, '0') + str);
							}
							console.log(meta.id, "reloaded");
						}
					} else if(data.action === "PRECHUCK"){
						const meta = ws.deserializeAttachment();
						const str = this.PRECHUCK(meta);
						if(str === ""){ console.error("Error in prechuck, empty response str"); }
						else if(str === "INFO"){
							const meta = ws.deserializeAttachment();
							let str = this.INFO(meta);
							ws.send(str.length.toString(16).padStart(8, '0') + str);
							console.error(meta.id, "was desynced");
						} else{
							for(const wss of this.ctx.getWebSockets().filter(wss => wss.readyState == WebSocket.OPEN)){
								wss.send(str.length.toString(16).padStart(8, '0') + str);
							}
							console.log(meta.id, "prechucked");
						}
					} else if(data.action === "CHUCK"){
						const meta = ws.deserializeAttachment();
						const str = this.CHUCK(meta);
						if(str === ""){ console.error("Error in reload, empty response str"); }
						else if(str == "OK"){ console.log(meta.id, "chucked"); }
						else if(str === "INFO"){
							const meta = ws.deserializeAttachment();
							let str = this.INFO(meta);
							ws.send(str.length.toString(16).padStart(8, '0') + str);
							console.error(meta.id, "was desynced");
						} else{
							for(const wss of this.ctx.getWebSockets().filter(wss => wss.readyState == WebSocket.OPEN)){
								wss.send(str.length.toString(16).padStart(8, '0') + str);
							}
							console.log(meta.id, "chucked");
						}
					}
				}
			} catch(error){ console.error("Error at input:", error.message); }
		}
	}
	async webSocketClose(ws){
		const meta = ws.deserializeAttachment();
		console.log(meta.id + " left");
		this.ctx.storage.sql.exec(`DELETE FROM ENTITYS WHERE id=?`, meta.id);
		this.ctx.storage.sql.exec(`DELETE FROM OBJECTS WHERE json_extract(body, '$.tag') = ?`, meta.id);
		ws.close();

		for(const wss of this.ctx.getWebSockets().filter(wss => wss.readyState == WebSocket.OPEN)){
			let str = this.INFO(wss.deserializeAttachment())
			wss.send(str.length.toString(16).padStart(8, '0') + str);
		}
	}
// enum class Class {
//     shogun,
//     demo, 
//     riot,
//     med,
//     lite
// };
// enum class State {
//     ready,
//     block,
//     unblock,
//     fire,
//     chuck,
//     reload,

	// preload,
	// prechuck,

	// bullet,
	// pipe,
// };
	getDur(type, state){
		switch(state){
			case 0: return 0;
			case 1: return blockT[type];
			case 2: return unblockT[type];
			case 3: return fireT[type];
			case 5: return reloadT[type];
			case 6: return prereloadT[type];
			case 7: return chuckT[type];
			case 8: return bullT[0];
			case 9: return bullT[1];
			default: return 0;
		}
	};
	OBJECTHandler(){
		const objobj = this.ctx.storage.sql.exec(`SELECT * FROM OBJECTS`).toArray();
		for(let i = 0; i < objobj.length; ++i){
			const json = JSON.parse(objobj[i].body);
			const hittime = json.lstate + this.getDur(0, json.type);
			if(Date.now() >= hittime){
				const entobj = this.ctx.storage.sql.exec(`SELECT * FROM ENTITYS`).toArray();
				entobj.sort((a, b) => new Date(a.date) - new Date(b.date));
				const index = entobj.findIndex(item => item.id === json.targetid);
				const entjson = JSON.parse(entobj[index].body);
				let str;
				if(entjson.state !== 1 || entjson.lstate > hittime - this.getDur(entjson.type, 1)){
					let newhp = entjson.health - 25 <= 0 ? entjson.mhealth : entjson.health - 25;
					this.ctx.storage.sql.exec(`UPDATE ENTITYS SET body = json_set(body, '$.health', ${newhp}) WHERE id = '${json.targetid}'`);
					str = JSON.stringify({
						act: "HIT",
						index: index,
						health: newhp,
						id: objobj[i].id
					});
				}
				else{
					str = JSON.stringify({
						act: "KING",
						id: objobj[i].id
					});
				}
				for(const wss of this.ctx.getWebSockets().filter(wss => wss.readyState == WebSocket.OPEN)){
					wss.send(str.length.toString(16).padStart(8, '0') + str);
				}
				this.ctx.storage.sql.exec(`DELETE FROM OBJECTS WHERE id = '${objobj[i].id}'`)
			}
		}
	}
	INFO(meta){
		const entobj = this.ctx.storage.sql.exec(`SELECT * FROM ENTITYS`).toArray();
		entobj.sort((a, b) => new Date(a.date) - new Date(b.date));
		let phealth = [];
		let pmhealth = [];
		let pclass = [];
		let pteam = [];
		let pstate = [];
		let plstate = [];
		let entjson = {};
		for(let i = 0; i < entobj.length; ++i){
			const json = JSON.parse(entobj[i].body);
			phealth.push(json.health);
			pmhealth.push(json.mhealth);
			pclass.push(json.type);
			pteam.push(json.team);
			pstate.push(json.state);
			plstate.push(json.lstate);
			if(entobj[i].id === meta.id){
				entjson.type = json.type;
				entjson.health = json.health;
				entjson.mhealth = json.mhealth;
				entjson.team = json.team;
				entjson.ammo = json.ammo;
				entjson.mammo = json.mammo;
				entjson.chucked = json.chucked;
				entjson.state = json.state;
				entjson.lstate = json.lstate;
				entjson.index = i;
			}
		}

		const objobj = this.ctx.storage.sql.exec(`SELECT * FROM OBJECTS`).toArray();
		let otype = [];
		let otarget = [];
		let oorigin = [];
		let olstate = [];
		let oid = [];
		for(let i = 0; i < objobj.length; ++i){
			const json = JSON.parse(objobj[i].body);
			otype.push(json.type - 8);
			otarget.push(json.target);
			oorigin.push(json.origin);
			olstate.push(json.lstate);
			oid.push(objobj[i].id);
		}

		let str = JSON.stringify({
			act: "INFO",
			id: meta.id,
			type: entjson.type,
			health: entjson.health,
			mhealth: entjson.mhealth,
			team: entjson.team,
			ammo: entjson.ammo,
			mammo: entjson.mammo,
			chucked: entjson.chucked,
			index: entjson.index,
			state: entjson.state,
			lstate: entjson.lstate,
			
			pcount: entobj.length,
			phealth: phealth,
			pmhealth: pmhealth,
			pclass: pclass,
			pteam: pteam,
			pstate: pstate,
			plstate: plstate,

			otype: otype,
			otarget: otarget,
			oorigin: oorigin,
			olstate: olstate,
			oid: oid
		});
		return str;
	}
	BLOCK(meta){
		const entobj = this.ctx.storage.sql.exec(`SELECT * FROM ENTITYS`).toArray();
		entobj.sort((a, b) => new Date(a.date) - new Date(b.date));
		const index = entobj.findIndex(item => item.id === meta.id);
		if(index === -1){ return ""; }
		const json = JSON.parse(entobj[index].body);
		if((json.state === 2 || json.state === 3) && this.getDur(json.type, json.state) > Date.now() - json.lstate){ return "INFO"; }
		
		const stamp = Date.now();
		this.ctx.storage.sql.exec(`UPDATE ENTITYS SET body = json_set(body, '$.state', 1, '$.lstate', ${stamp}) WHERE id = '${meta.id}'`);
		let str = JSON.stringify({
			act: "BLOCK",
			index: index,
			lstate: stamp
		});
		return str;
	}
	UNBLOCK(meta){
		const entobj = this.ctx.storage.sql.exec(`SELECT * FROM ENTITYS`).toArray();
		entobj.sort((a, b) => new Date(a.date) - new Date(b.date));
		const index = entobj.findIndex(item => item.id === meta.id);
		if(index === -1){ return ""; }
		const json = JSON.parse(entobj[index].body);
		if(json.state !== 1 || this.getDur(json.type, json.state) > Date.now() - json.lstate){ return "INFO"; }
		
		const stamp = Date.now();
		this.ctx.storage.sql.exec(`UPDATE ENTITYS SET body = json_set(body, '$.state', 2, '$.lstate', ${stamp}) WHERE id = '${meta.id}'`);
		let str = JSON.stringify({
			act: "UNBLOCK",
			index: index,
			lstate: stamp
		});
		return str;
	}
	FIRE(meta, target){
		const entobj = this.ctx.storage.sql.exec(`SELECT * FROM ENTITYS`).toArray();
		entobj.sort((a, b) => new Date(a.date) - new Date(b.date));
		const index = entobj.findIndex(item => item.id === meta.id);
		if(index === -1){ return ""; }
		const json = JSON.parse(entobj[index].body);
		if(json.state === 2 && this.getDur(json.type, json.state) > Date.now() - json.lstate){ return "INFO"; }
		if(json.state === 1){ return "INFO"; }
		if(!json.chucked && (json.type == 0 || json.type == 2)){ return "INFO"; }
		if(json.ammo <= 0){ return "INFO"};
		if(target >= entobj.length){ return "INFO"; }
		if(JSON.parse(entobj[target].body).team === json.team){ return "INFO"; }

		const stamp = Date.now();
		const objid = crypto.randomUUID();
		this.ctx.storage.sql.exec(`UPDATE ENTITYS SET body = json_set(body, '$.state', 3, '$.lstate', ${stamp}, '$.chucked', json('false'), '$.ammo', ${json.ammo - 1}) WHERE id = '${meta.id}'`);
		this.ctx.storage.sql.exec(
			`INSERT INTO OBJECTS ( id, body ) VALUES ( ?, ? )`,
			objid,
			JSON.stringify({
				tag: meta.id,
				type: 8,
				lstate: stamp,
				origin: index,
				targetid: entobj[target].id,
				target: target
			})
		)
		let str = JSON.stringify({
			act: "FIRE",
			index: index,
			lstate: stamp,
			type: 0,
			target: target,
			id: objid
		});
		return str;
	}
	PRERELOAD(meta){
		const entobj = this.ctx.storage.sql.exec(`SELECT * FROM ENTITYS`).toArray();
		entobj.sort((a, b) => new Date(a.date) - new Date(b.date));
		const index = entobj.findIndex(item => item.id === meta.id);
		if(index === -1){ return ""; }
		const json = JSON.parse(entobj[index].body);
		if((json.state === 2 || json.state === 3 || json.state === 0 || json.state === 4) && this.getDur(json.type, json.state) + this.getDur(json.type, 6) > Date.now() - json.lstate){ return "INFO"; }
		if(json.state === 5 || json.state === 1){ return "INFO"; }
		if(json.ammo >= json.mammo){ return "INFO"};

		const stamp = Date.now();
		this.ctx.storage.sql.exec(`UPDATE ENTITYS SET body = json_set(body, '$.state', 5, '$.lstate', ${stamp}) WHERE id = '${meta.id}'`);
		let str = JSON.stringify({
			act: "PRERELOAD",
			index: index,
			lstate: stamp
		});
		return str;
	}
	RELOAD(meta){
		const entobj = this.ctx.storage.sql.exec(`SELECT * FROM ENTITYS`).toArray();
		entobj.sort((a, b) => new Date(a.date) - new Date(b.date));
		const index = entobj.findIndex(item => item.id === meta.id);
		if(index === -1){ return ""; }
		const json = JSON.parse(entobj[index].body);
		if(json.state !== 5){ return "INFO"; }
		if(this.getDur(json.type, json.state) > Date.now() - json.lstate){ return "INFO"; }
		if(json.ammo >= json.mammo){ return "INFO"};

		const stamp = Date.now();
		this.ctx.storage.sql.exec(`UPDATE ENTITYS SET body = json_set(body, '$.state', ${json.ammo + 1 === json.mammo ? 0 : 5}, '$.lstate', ${stamp}, '$.ammo', ${json.ammo + 1}) WHERE id = '${meta.id}'`);
		if(json.ammo + 1 === json.mammo){ return "OK"; }
		else{
			let str = JSON.stringify({
				act: "PRERELOAD",
				index: index,
				lstate: stamp
			});
			return str;
		}
	}
	PRECHUCK(meta){
		const entobj = this.ctx.storage.sql.exec(`SELECT * FROM ENTITYS`).toArray();
		entobj.sort((a, b) => new Date(a.date) - new Date(b.date));
		const index = entobj.findIndex(item => item.id === meta.id);
		if(index === -1){ return ""; }
		const json = JSON.parse(entobj[index].body);
		if((json.state === 2 || json.state === 3) && this.getDur(json.type, json.state) > Date.now() - json.lstate){ return "INFO"; }
		if(json.state === 5 || json.state == 1){ return "INFO"; }
		if(json.chucked){ return "INFO"};

		const stamp = Date.now();
		this.ctx.storage.sql.exec(`UPDATE ENTITYS SET body = json_set(body, '$.state', 4, '$.lstate', ${stamp}) WHERE id = '${meta.id}'`);
		let str = JSON.stringify({
			act: "PRECHUCK",
			index: index,
			lstate: stamp
		});
		return str;
	}
	CHUCK(meta){
		const entobj = this.ctx.storage.sql.exec(`SELECT * FROM ENTITYS`).toArray();
		entobj.sort((a, b) => new Date(a.date) - new Date(b.date));
		const index = entobj.findIndex(item => item.id === meta.id);
		if(index === -1){ return ""; }
		const json = JSON.parse(entobj[index].body);
		if(json.state !== 4){ return "INFO"; }
		if(this.getDur(json.type, 7) > Date.now() - json.lstate){ return "INFO"; }
		if(json.ammo >= json.mammo){ return "INFO"};

		const stamp = Date.now();
		this.ctx.storage.sql.exec(`UPDATE ENTITYS SET body = json_set(body, '$.state', 0, '$.lstate', ${stamp}, '$.chucked', json('true')) WHERE id = '${meta.id}'`);
		return "OK";
	}
}

export default {
	async fetch(request, env, ctx) {
        if(request.headers.get("Upgrade") === "websocket"){
			const ID = env.MAIN.idFromName("MAIN");
			const DO = env.MAIN.get(ID);
			return await DO.fetch(request);
        }
		else{ return new Response("Running"); }
	},
};
